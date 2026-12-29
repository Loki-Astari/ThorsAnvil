#ifndef THORSANVIL_NISSE_MCP_SERVER_TYPE_TOOL_H
#define THORSANVIL_NISSE_MCP_SERVER_TYPE_TOOL_H

#include "NisseMCPConfig.h"
#include "ActionTool.h"
#include "Reactor.h"

#include <string>
#include <sstream>
#include <initializer_list>
#include <ranges>
#include <utility>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class ServerToolTransport
{
    ActionTransport<Action::ToolCall>&      transport;
    Data::OptCRefResultMetaObject           responseMeta;
    Data::ResultType                        responseResultType;
    OptBool                                 responseIsError;
    public:
        ServerToolTransport(Data::OptResultMetaObject& meta, ActionTransport<Action::ToolCall>& transport)
            : transport{transport}
            , responseMeta{meta}
            , responseResultType{Data::ResultType::complete}
        {}

        void meta(Data::ResultMetaObject const& meta)   {responseMeta = meta;}
        void resulType(Data::ResultType type)           {responseResultType = type;}
        void isError(bool error)                        {responseIsError = error;}

        template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_value_t<R>, Data::ContentBlock>
        void sendResponse(R contents)
        {
            transport.sendResponse(Data::CallToolResultOut{responseMeta, responseResultType, contents, responseIsError});
        }
        void sendResponse(Data::ContentBlock content)   {sendResponse(std::initializer_list<Data::ContentBlock>{content});}
        void sendResponse()                             {sendResponse(std::initializer_list<Data::ContentBlock>{});}

        template<typename T>
        void sendStructuredData(T const& data)
        {
            static const ThorsAnvil::Serialize::PrinterConfig config{ThorsAnvil::Serialize::OutputType::Stream};

            std::stringstream  content;
            content << ThorsAnvil::Serialize::jsonExporter(data, config);

            transport.sendResponse(Data::CallToolStructuredResultOut<T>{responseMeta, responseResultType, std::initializer_list<Data::ContentBlock>{Data::TextContent{.text = std::move(content).str()}}, data, responseIsError});
        }

        template<typename Param>
        requires std::is_same_v<Param, Data::ElicitRequestParams>
              || std::is_same_v<Param, Data::CreateMessageRequestParams>
              || std::is_same_v<Param, Data::ListRootsRequestParams>
        void sendInputRequest(std::string name, Param param)
        {
            transport.sendInputRequest(responseMeta, {}, std::move(name), std::move(param));
        }
};
class Tool: public Data::Tool
{
        static const MapJSONObject    defaultArguments;
    public:
        virtual ~Tool()     {}
        virtual void call(ServerToolTransport& toolTransport, Data::MapPODValue const& values, Data::InputResponses const& input) = 0;
        bool validateArguments(ServerToolTransport& toolTransport, Data::MapPODValue& values) const;
    private:
        bool validateType(ServerToolTransport& toolTransport, std::string const& argumentName, Data::PODValue const& argumentValue, Data::Property const& property) const;
        bool validateNull(ServerToolTransport& toolTransport, std::string const& argumentName, Data::Property const& property) const;
        bool validateBool(ServerToolTransport& toolTransport, std::string const& argumentName, bool const& value, Data::Property const& property) const;
        bool validateString(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value, Data::Property const& property) const;
        bool validateInteger(ServerToolTransport& toolTransport, std::string const& argumentName, long const& value, Data::Property const& property) const;
        bool validateNumber(ServerToolTransport& toolTransport, std::string const& argumentName, double const& value, Data::Property const& property) const;
        bool validateObject(ServerToolTransport& toolTransport, std::string const& argumentName, JSONObject const& value, Data::Property const& property) const;
        bool validateArray(ServerToolTransport& toolTransport, std::string const& argumentName, JSONObject const& value, Data::Property const& property) const;

        bool validateURI(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const;
        bool validateEMail(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const;
        bool validateDate(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const;
        bool validateDateTime(ServerToolTransport& toolTransport, std::string const& argumentName, std::string const& value) const;
};
}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "ServerTypeTool.source"
#endif

#endif
