#ifndef THORSANVIL_NISSE_MCP_SERVER_H
#define THORSANVIL_NISSE_MCP_SERVER_H

#include "NisseMCPConfig.h"
#include "ServerConfig.h"
#include "ActionDiscovery.h"
#include "ServerTypePrompt.h"
#include "ServerTypeResource.h"
#include "ServerTypeTool.h"
#include "Reactor.h"

#include "ThorSerialize/JsonThor.h"

#include <string>
#include <vector>
#include <optional>
#include <algorithm>

namespace ThorsAnvil::Nisse::MCP
{

class ServerConfig;
class Server: public Reactor
{
    friend struct CompletionCaller;

    ServerConfig                            args;
    Transport&                              transport;
    std::vector<ServerType::Prompt*>        prompts;
    std::vector<ServerType::Tool*>          tools;
    std::vector<ServerType::Resource*>      resources;
    std::vector<ServerType::Resource*>      resTemplates;
    std::vector<ServerType::Prompt*>        promptCompletion;
    std::vector<ServerType::Resource*>      resTemplCompletion;

    public:
        Server(ServerConfig&& args, Transport& transport);

        void addPrompt(ServerType::Prompt& prompt);
        void addTool(ServerType::Tool& tool);
        void addResource(ServerType::Resource& resource);

    protected:
        // Data sent to all requests.
        // By default nothing. But a server implementation can set this up as required.
        Data::OptResultMetaObject&          meta;

    private:
        // Used by discoverRequest()
        template<typename R, typename T>
        static std::optional<R> buildCapability(std::vector<T*> const& data, bool updateNotify);
        template<typename R, typename T1, typename T2 = T1>
        static std::optional<R> buildCapability(std::vector<T1*> const& data1, std::vector<T2*> const& data2, bool updateNotify);

        // Used by promptList(), toolList(), resourceList()
        template<typename Action, typename Source>
        typename Action::Response getList(Data::PaginatedRequestParams const& param, std::vector<Source*> const& source);

        // Callback function when a message is received by the server.
        void discoverRequest(Data::RequestParams&& param, ActionTransport<Action::DiscoverRequest>& transport);
        void promptList(Data::PaginatedRequestParams&& param, ActionTransport<Action::PromptList>& transport);
        void toolList(Data::PaginatedRequestParams&& param, ActionTransport<Action::ToolList>& transport);
        void resourceList(Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceList>& transport);
        void resourceTemplateList(Data::PaginatedRequestParams&& param, ActionTransport<Action::ResourceTemplatesList>& transport);
        void promptGet(Data::GetPromptRequestParams&& param, ActionTransport<Action::PromptGet>& transport);
        void readResouce(Data::ReadResourceRequestParams&& param, ActionTransport<Action::ResourceRead>& transport);
        void toolCall(Data::CallToolRequestParams&& param, ActionTransport<Action::ToolCall>& transport);
        void completionCompletePrompt(Data::PromptReference const& promptRef, Data::CompleteRequestParams& param, ActionTransport<Action::CompletionComplete>& transport);
        void completionCompleteRefTemp(Data::ResourceTemplateReference const& resTempRef, Data::CompleteRequestParams& param, ActionTransport<Action::CompletionComplete>& transport);
};

template<typename Action, typename Source>
typename Action::Response Server::getList(Data::PaginatedRequestParams const& param, std::vector<Source*> const& source)
{
    std::size_t cursor = std::stoul(param.cursor.value_or("0"));
    std::vector<Ref<typename Action::List>>   local;
    static const std::size_t localBlockSize = 5;

    const std::size_t start = cursor;
    const std::size_t end   = std::min(start + localBlockSize, source.size());
    std::size_t loop = start;

    // Note: This version assumes all object are added to the list.
    //       When we add sessions then there may resource that are not available to all resources.
    //       May need to add filter functionality here.
    for (; loop < end; ++loop) {
        local.emplace_back(*source[loop]);
    }

    // Note: If we add filter functionality then continue adding to loop if items can be removed.
    //       This may reduce the number of calls from the client.
    return {local, Data::ResultType::complete, loop >= source.size() ? OptString{} : std::to_string(loop), Data::CacheScope::Public, 600000, meta};
}
struct CompletionCaller
{
    using Action = ActionTransport<Action::CompletionComplete>;

    Server&                         server;
    Data::CompleteRequestParams&    param;
    Action&                         transport;

    CompletionCaller(Server& server, Data::CompleteRequestParams& param, Action& transport)
        : server{server}
        , param{param}
        , transport{transport}
    {}

    void operator()(Data::PromptReference const& promptRef)             {server.completionCompletePrompt(promptRef, param, transport);}
    void operator()(Data::ResourceTemplateReference const& resTempRef)  {server.completionCompleteRefTemp(resTempRef, param, transport);}
};


}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "Server.source"
#endif

#endif
