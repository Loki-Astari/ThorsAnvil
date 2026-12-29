#ifndef THORSANVIL_NISSE_MCP_SERVER_TYPE_RESOURCE_H
#define THORSANVIL_NISSE_MCP_SERVER_TYPE_RESOURCE_H

#include "NisseMCPConfig.h"
#include "ActionResource.h"
#include "ActionCompletion.h"
#include "Reactor.h"
#include "PathChecker.h"
#include "ServerTypeCompletion.h"

#include <string>
#include <string_view>
#include <type_traits>
#include <initializer_list>
#include <utility>
#include <ranges>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class ResourceActionTransport
{
    ActionTransport<Action::ResourceRead>&  transport;
    Data::OptCRefResultMetaObject           responseMeta;
    Data::ResultType                        responseResultType;
    long                                    responseTtlMs;
    Data::CacheScope                        responseCacheScope;

    public:
        ResourceActionTransport(Data::OptResultMetaObject& meta, ActionTransport<Action::ResourceRead>& transport)
            : transport{transport}
            , responseMeta{meta}
            , responseResultType{Data::ResultType::complete}
            , responseTtlMs{60'000}
            , responseCacheScope{Data::CacheScope::Public}
        {}

        void meta(Data::ResultMetaObject& meta)     {responseMeta = meta;}
        void resultType(Data::ResultType type)      {responseResultType = type;}
        void ttlMs(long ttl)                        {responseTtlMs = ttl;}
        void cacheScope(Data::CacheScope scope)     {responseCacheScope = scope;}

        template<std::ranges::input_range R>
        requires Data::TextBlobResourceContentElement<std::ranges::range_value_t<R>>
        void sendResponse(R contentResources)
        {
            transport.sendResponse(Data::ReadResourceResultOut{responseMeta, responseResultType, responseTtlMs, responseCacheScope, contentResources});
        }
        void sendResponse(Data::TextBlobResourceContentRange const& contentResource)    {sendResponse(std::initializer_list<Data::TextBlobResourceContentRange>{contentResource});}
        void sendResponse(Data::TextBlobResourceContent const& contentResource)         {sendResponse(std::initializer_list<Data::TextBlobResourceContent>{contentResource});}
        void sendResponse()                                                             {sendResponse(std::initializer_list<Data::TextBlobResourceContentRange>{});}

        template<typename Param>
        requires std::is_same_v<Param, Data::ElicitRequestParams>
              || std::is_same_v<Param, Data::CreateMessageRequestParams>
              || std::is_same_v<Param, Data::ListRootsRequestParams>
        void sendInputRequest(std::string name, Param param)
        {
            transport.sendInputRequest(responseMeta, {}, std::move(name), std::move(param));
        }
};

class Resource: public Data::Resource
{
    PathChecker pathChecker;
    public:
        Resource(std::string_view uriValue)
            : pathChecker{uriValue}
        {
            if (pathChecker.isTemplate()) {
                uriTemplate = uriValue;
            }
            else {
                uri = uriValue;
            }
        }
        virtual ~Resource()  {}
        virtual void getResource(ResourceActionTransport& resourceTransport, MapString const& val) const = 0;
        virtual bool hasCompletion() const {return false;}
        virtual void complete(Data::ResourceTemplateReference const&, Data::CompleteRequestParams&, ServerType::CompletionActionTransport&) {}

        bool isTemplate()                                        const {return pathChecker.isTemplate();}
        bool matchURL(std::string_view uri, MapString& valueMap) const {return pathChecker.match(uri, valueMap);}
};
}

#endif
