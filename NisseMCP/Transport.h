#ifndef THORSANVIL_NISSE_MCP_TRANSPORT_H
#define THORSANVIL_NISSE_MCP_TRANSPORT_H

#include "NisseMCPConfig.h"
#include "SerializableId.h"
#include "JsonRPC.h"
#include "DataCommon.h"

#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/Logging.h"

#include <string>
#include <string_view>
#include <map>
#include <iostream>
#include <functional>
#include <utility>
#include <chrono>
#include <atomic>
#include <mutex>
#include <exception>

namespace ThorsAnvil::Nisse::MCP
{

template<typename Response>
using ResponseCB    = std::function<void(Response&&)>;
using ResponseFunc  = std::function<void(std::string_view)>;
using MapResponse   = std::map<Data::RequestId, ResponseFunc>;
using ActionFunc    = std::function<void(OptSerializableId const&, std::string_view)>;
using ErrorAction   = std::function<void(OptSerializableId const&, int)>;
using MapAction     = std::map<std::string, ActionFunc>;

struct LogInfo
{
    std::string_view    user;
    long                timestamp = std::chrono::duration_cast<std::chrono::milliseconds>(std::chrono::system_clock::now().time_since_epoch()).count();
    public:
        LogInfo(std::string_view user)
            : user{user}
        {}
};
struct LogInfoInternal: public LogInfo
{
    // When used in sendError().
    // This will result in the LogInfoInternal object being put in the local log file (for debugging)
    // while the 'LogInfo' is sent across the wire the Client.
    // This is to prevent the leakage of sensative information outside the server.
    using ReturnType = LogInfo;

    std::string_view    input;
    OptStringView       exception;
    public:
        LogInfoInternal(std::string_view user, std::string_view input)
            : LogInfo{user}
            , input{input}
        {}
        LogInfoInternal(std::string_view user, std::string_view input, std::string_view exception)
            : LogInfo{user}
            , input{input}
            , exception{exception}
        {}
};

/* Used for reading LogInfoInternal from the stream */
struct LogInfoRead
{
    std::string     user;
    long            timestamp;
};


}
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::LogInfo,           user, timestamp);
ThorsAnvil_ExpandTrait(ThorsAnvil::Nisse::MCP::LogInfo, ThorsAnvil::Nisse::MCP::LogInfoInternal, input, exception);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::LogInfoRead, user, timestamp);

namespace ThorsAnvil::Nisse::MCP
{
class Transport
{
    public:
        static ThorsAnvil::Serialize::PrinterConfig const& outputConfig();
        static ThorsAnvil::Serialize::ParserConfig const&  inputConfig();
    public:

    std::mutex          responseLock;
    MapResponse         responseMap;
    std::istream&       input;
    std::ostream&       output;
    ErrorAction         errorCB;

    // Each call returns a unique id, even when called from several threads at once.
    // Relaxed ordering is enough: we only need uniqueness, not ordering with other memory.
    static long getNextId()
    {
        static std::atomic<long> count{0};

        return count.fetch_add(1, std::memory_order_relaxed) + 1;
    }
    bool isValidRequest(JsonRPCInput const& request);

    public:
        Transport(std::istream& in, std::ostream& out, ErrorAction&& errorCB = [](OptSerializableId const&, int){})
            : input{in}
            , output{out}
            , errorCB{std::move(errorCB)}
        {}
        virtual ~Transport()    {}

        template<typename Action>
        Data::RequestId sendRequest(typename Action::Request const& request, ResponseCB<typename Action::ClientResponse>&& action)
        {
            using Request = typename Action::Request;
            using Resonse = typename Action::ClientResponse;
            Data::RequestId id = getNextId();
            {
                std::unique_lock    guard(responseLock);
                responseMap[id] = [&, id, action = std::move(action)](std::string_view result)
                {
                    Resonse        response;
                    if (!(result >> ThorsAnvil::Serialize::jsonImporter(response, inputConfig()))) {
                        sendError(id, MCPInvalidParam{LogInfoInternal{"me", result}}, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Result shape is not the same as expected");
                        return;
                    }
                    try
                    {
                        action(std::move(response));
                    }
                    catch (std::exception const& e)
                    {
                        sendError(id, MCPInternalError{LogInfoInternal{"me", result, e.what()}} , "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Application Code Exception");
                    }
                    catch (...)
                    {
                        sendError(id, MCPInternalError{LogInfoInternal{"me", result, "unknown"}}, "ThorsAnvil::Nisse::MCP::Transport", "sendRequest", "Application Code Exception");
                    }
                };
            }
            // std::cerr << "sendRequest: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{id, Action::method(), request}, outputConfig()) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{id, Action::method(), request}, outputConfig()) << std::endl;
            return id;
        }
        template<typename Action>
        void sendNotification(typename Action::Request const& request)
        {
            using Request  = typename Action::Request;
            // std::cerr << "sendNotification: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{Action::method(), request}, outputConfig()) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCRequest<Request>{Action::method(), request}, outputConfig()) << std::endl;
        }
        template<typename Response>
        void sendResponse(SerializableId id, Response const& response)
        {
            // std::cerr << "sendResponse: " << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response const>{std::move(id), response}, outputConfig()) << "\n";
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCResponse<Response const>{std::move(id), response}, outputConfig()) << std::endl;
        }
        template<typename ErrorData = LogInfoInternal>
        void sendError(OptSerializableId const& id, ErrorOut<ErrorData> const& error, std::string_view logClass = "", std::string_view logMethod ="", std::string_view logMessage = "")
        {
            ThorsLogInfoWithData(error.logData, logClass, logMethod, logMessage);
            errorCB(id, error.code);
            output << ThorsAnvil::Serialize::jsonExporter(JsonRPCErrorOut<ErrorData>{id, error}, outputConfig()) << std::endl;
        }

        bool getRequestOrNotification(JsonRPCInput& request);
};

}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "Transport.source"
#endif

#endif
