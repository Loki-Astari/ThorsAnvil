#ifndef THORSANVIL_NISSE_MCP_REACTOR_H
#define THORSANVIL_NISSE_MCP_REACTOR_H

#include "NisseMCPConfig.h"
#include "Transport.h"
#include "DataInput.h"
#include "SerializableId.h"

#include <string>
#include <string_view>
#include <chrono>
#include <functional>
#include <exception>
#include <utility>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP
{

class Transport;
template<typename Action>
class ActionTransport
{
    Transport&          transport;
    OptSerializableId   id;
    bool                replied;
    public:
        ActionTransport(Transport& transport, OptSerializableId const& id)
            : transport{transport}
            , id{id}
            , replied{false}
        {}
        ~ActionTransport()
        {
            if (id.has_value() && !replied) {
                transport.sendError(id.value(), MCPInternalError{LogInfoInternal{"me", "Destroying"}}, "ThorsAnvil::Nisse::MCP::ActionTransport", "~ActionTransport", "No response was sent to the client. Generating error");
            }
        }
        bool hasReplied() const {return replied;}

        void sendRequest(typename Action::Request const& request, ResponseCB<typename Action::Response>&& action) const
        {
            transport.sendRequest<Action>(request, std::move(action));
        }
        void sendNotification(typename Action::Request const& request)    const
        {
            transport.sendNotification<Action>(request);
        }
        template<typename ErrorData = LogInfoInternal>
        void sendError(ErrorOut<ErrorData> const& error, std::string_view className = "", std::string_view method = "", std::string_view message = "")
        {
            if (replied) {
                ThorsLogError("ThorsAnvil::Nisse::MCP::ActionTransport", "sendError", "Reply has already been sent to client");
                return;
            }
            using namespace std::string_view_literals;
            if (!checkValue("error"sv)) {
                return;
            }
            transport.sendError(id.value(), error, className, method, message);
            replied = true;
        }
        template<typename Response>
        void sendResponse(Response const& response)
        {
            if (replied) {
                ThorsLogError("ThorsAnvil::Nisse::MCP::ActionTransport", "sendResponse", "Reply has already been sent to client");
                return;
            }
            using namespace std::string_view_literals;
            if (!checkValue("response"sv)) {
                return;
            }
            transport.sendResponse(id.value(), response);
            replied = true;
        }

        template<typename Param>
        void sendInputRequest(Data::OptCRefResultMetaObject meta, OptString requestState, std::string name, Param params)
        requires
              (Action::inputRequestValid) &&
              (
                   std::is_same_v<Param, Data::ElicitRequestParams>
                || std::is_same_v<Param, Data::CreateMessageRequestParams>
                || std::is_same_v<Param, Data::ListRootsRequestParams>
              )
        {
            if (replied) {
                ThorsLogError("ThorsAnvil::Nisse::MCP::ActionTransport", "sendInputRequest", "Reply has already been sent to client");
                return;
            }
                using namespace std::string_view_literals;
            if (!checkValue("InputRequest"sv)) {
                return;
            }

            transport.sendResponse(id.value(), Data::InputRequiredResult
            {
                ._meta = meta,
                .resultType = Data::ResultType::input_required,
                .inputRequests =
                {
                    {std::move(name), typename Param::Request
                        {
                            .params = std::move(params)
                        }
                    }
                },
                .requestState = std::move(requestState)
            });
            replied = true;
        }
    private:
        bool checkValue(std::string_view action)
        {
            if (!id.has_value()) {
                ThorsLogError("ThorsAnvil::Nisse::MCP::ActionTransport", "checkValue", "Sending ", action, " from a notification is not allowed");
                return false;
            }
            return true;
        }
};


class Reactor
{
    MapAction       actionMap;
    Transport&      transport;
    bool            running;

    public:
        Reactor(Transport& transport);
        void run();

        bool isRunning() const {return running;}

        template<typename F, typename Rep, typename Period>
            void addTimer(std::chrono::duration<Rep, Period> /*timer*/, F&& /*action*/)
        {
            // TODO: When we upgrade to Nisse Server.
            //       This becomes easy. So we will pass on it until the functionality is added.
        }

        template<typename Action>
        void addAction(std::function<void(typename Action::Request&&, ActionTransport<Action>&)>&& func)
        {
            actionMap[Action::method()] = [&, func = std::move(func)](OptSerializableId const& id, std::string_view param)
            {
                using Request  = typename Action::Request;
                //using Response = typename Action::Response;

                Request    request;
                if (!(param >> ThorsAnvil::Serialize::jsonImporter(request, Transport::inputConfig()))) {
                    transport.sendError(id, MCPInvalidParam{LogInfoInternal{"me", param}}, "ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Result shape is not the same as expected");
                    return;
                }

                ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Handling request");
                ActionTransport<Action>     localTransport{transport, id};
                try
                {
                    func(std::move(request), localTransport);
                }
                catch (ErrorOut<LogInfoInternal> const& e)
                {
                    transport.sendError(id, e, "ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Application Code Exception");
                }
                catch (ErrorOut<ErrorMsg> const& e)
                {
                    transport.sendError(id, e, "ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Application Code Exception");
                }
                catch (std::exception const& e)
                {
                    transport.sendError(id, MCPInternalError{LogInfoInternal{"me", param, e.what()}}, "ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Application Code Exception");
                }
                catch (...)
                {
                    transport.sendError(id, MCPInternalError{LogInfoInternal{"me", param, "unknown"}}, "ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Application Code Exception");
                }
                ThorsLogInfo("ThorsAnvil::Nisse::MCP::Reactor", "addAction", "Handling request DONE");
            };
        }
};

}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "Reactor.source"
#endif

#endif
