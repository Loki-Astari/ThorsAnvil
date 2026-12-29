#ifndef THORSANVIL_NISSE_MCP_CLIENT_H
#define THORSANVIL_NISSE_MCP_CLIENT_H

#include "NisseMCPConfig.h"
#include "ClientInterface.h"
#include "Reactor.h"
#include "Transport.h"

#include "ThorsSocket/SocketStream.h"

#include <array>
#include <chrono>
#include <thread>
#include <functional>

namespace ThorsAnvil::Nisse::MCP
{


enum CahceState {Discovered, DiscoveredButOutdated};
// Note: If you update this update the 5 in CacheInfos
enum CachedData {Discovery, PromptList, ToolList, ResourceList, ResTemplateList};
using Time = std::chrono::time_point<std::chrono::system_clock>;
struct CacheInfo
{
    bool        serverNotify    = false;           // If the server will notify us of changes.
    bool        forceUpdate     = false;            // If the user has asked us to automatically fetch on expirey (TODO)
    Time        expires         = std::chrono::system_clock::now();
};
using CacheInfos = std::array<CacheInfo, 5>;

enum ClientFailState {OK, Init, ResultTypeNotComplete, NoVersionOverlap};
class ClientConfig;
class Client
{
    // Connection.
    ThorsAnvil::ThorsSocket::SocketStream   application;
    Transport                   transport;
    Reactor                     reactor;
    std::thread                 reactorThread;


    Versions                    requestedVersion;
    Version                     currentVersion;

    // Cache State of serverInfo
    CacheInfos                  cacheState;

    ClientType::ServerInfo      serverInfo;
    ClientType::Prompts         prompts;
    ClientType::Tools           tools;
    ClientType::Resources       resources;
    ClientType::Resources       resTemplate;
    ClientFailState             state;

    public:
        Client(ClientConfig&& args);
        ~Client();

        CahceState                      checkState(CachedData data)   const   {return cacheExpired(data) ? DiscoveredButOutdated : Discovered;}
        Version                         getProtocolVersion()                  {return currentVersion;}
        // Const verions of getters simply return reference to the data.
        ClientType::ServerInfo const&   getServerInfo()               const   {return serverInfo;}
        ClientType::Prompts const&      getPrompts()                  const   {return prompts;}
        ClientType::Tools const&        getTools()                    const   {return tools;}
        ClientType::Resources const&    getResources()                const   {return resources;}
        ClientType::Resources const&    getResTemplate()              const   {return resTemplate;}
        // Note the non-const version has a parameter so you can't accidentally call it expecting the const version.
        // But they may also retrieve the data from the server.
        ClientType::ServerInfo const&   getServerInfo(bool force)             {if (force || cacheExpired(Discovery))        {retrieveFromServer(Discovery);}                            return serverInfo;}
        ClientType::Prompts const&      getPrompts(bool force)                {if (force || cacheExpired(PromptList))       {prompts.clear();   retrieveFromServer(PromptList);}        return prompts;}
        ClientType::Tools const&        getTools(bool force)                  {if (force || cacheExpired(ToolList))         {tools.clear();     retrieveFromServer(ToolList);}          return tools;}
        ClientType::Resources const&    getResources(bool force)              {if (force || cacheExpired(ResourceList))     {resources.clear(); retrieveFromServer(ResourceList);}      return resources;}
        ClientType::Resources const&    getResTemplate(bool force)            {if (force || cacheExpired(ResTemplateList))  {resTemplate.clear(); retrieveFromServer(ResTemplateList);} return resTemplate;}

        // sync retrieval TODO
        void retrieveFromServer(CachedData data);

        // async retrieval
        void retrieveFromServerDiscovery(std::function<void()>&& followup);
        void retrieveFromServerPromptList(std::function<void()>&& followup, OptString cursor = {});
        void retrieveFromServerToolList(std::function<void()>&& followup, OptString cursor = {});
        void retrieveFromServerResourceList(std::function<void()>&& followup, OptString cursor = {});
        void retrieveFromServerResTemplateList(std::function<void()>&& followup, OptString cursor = {});
    private:
        Version findMaximumSharedVersion(Versions const& client, Versions const& server);
        void error(OptSerializableId id, int code);
        bool cacheExpired(CachedData data)      const   {return cacheState[data].expires >= std::chrono::system_clock::now();}


        static ThorsAnvil::ThorsSocket::SocketStream buildApplication(ClientConfig& args);
};

}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "Client.source"
#endif

#endif
