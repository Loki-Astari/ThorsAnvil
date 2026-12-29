#ifndef THORSANVIL_NISSE_MCP_DATA_RESOURCE_H
#define THORSANVIL_NISSE_MCP_DATA_RESOURCE_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"
#include "RangeLink.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <vector>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Data
{

// Both types serialize to the same JSON (uri, mimeType, text, blob, _meta)
// so a range of either can be used for the contents of a ReadResourceResultOut.
template<typename T>
struct IsTextBlobResourceContentRange: std::bool_constant<
        std::is_same_v<std::decay_t<T>, TextBlobResourceContentRange> ||
        std::is_same_v<std::decay_t<T>, TextBlobResourceContent>>
{};
template<typename T>
concept TextBlobResourceContentElement = IsTextBlobResourceContentRange<T>::value;
using RangeTextBlobResourceContentRange = RangeLink<IsTextBlobResourceContentRange>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resource
// https://modelcontextprotocol.io/specification/2026-07-28/schema#resourcetemplate
struct Resource
{
    OptIcons                    icons;
    std::string                 name;
    OptString                   title;
    // One of these two must be set.
    // When used by the ServerType::Resource this constructor will check the input URI
    // and set the correct field (and make sure the other is unset).
    OptString                   uri;            // Set for resources
    OptString                   uriTemplate;    // Set for resource templates
    OptString                   description;
    OptString                   mimeType;
    OptAnnotations              annotations;
    OptLong                     size;           // only valid in resources.
    OptMetaObject /*veraoff*/   _meta;
};
using Resources = std::vector<Resource>;
using RefResources = std::vector<Ref<Resource>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listresourcesresult
struct ListResourcesResultOut
{
    RefResources                resources;
    ResultType                  resultType      = ResultType::complete;
    OptString                   nextCursor;
    CacheScope                  cacheScope      = CacheScope::Public;
    long                        ttlMs           = 60'000;
    OptCRefResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};
struct ListResourcesResultIn
{
    Resources                   resources;
    ResultType                  resultType      = ResultType::complete;
    OptString                   nextCursor;
    CacheScope                  cacheScope      = CacheScope::Public;
    long                        ttlMs           = 60'000;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#readresourcerequestparams
struct ReadResourceRequestParams
{
    RequestMetaObject           _meta;
    OptInputResponses           inputResponses;
    OptString                   requestState;
    std::string                 uri;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#readresourceresult
struct ReadResourceResultOut
{
    OptCRefResultMetaObject             _meta;
    ResultType                          resultType      = ResultType::complete;
    long                                ttlMs           = 60'000;
    CacheScope                          cacheScope      = CacheScope::Public;
    RangeTextBlobResourceContentRange   contents;
    // TODO [key: string]: unknown;
};
struct ReadResourceResultIn
{
    OptResultMetaObject                 _meta;
    ResultType                          resultType      = ResultType::complete;
    long                                ttlMs           = 60'000;
    CacheScope                          cacheScope      = CacheScope::Public;
    TextBlobResourceContents            contents;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listresourcetemplatesresult
struct ListResourceTemplatesResultOut
{
    RefResources                resourceTemplates;
    ResultType                  resultType      = ResultType::complete;
    OptString                   nextCursor;
    CacheScope                  cacheScope      = CacheScope::Public;
    long                        ttlMs           = 60'000;
    OptCRefResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};
struct ListResourceTemplatesResultIn
{
    Resources                   resourceTemplates;
    ResultType                  resultType      = ResultType::complete;
    OptString                   nextCursor;
    CacheScope                  cacheScope      = CacheScope::Public;
    long                        ttlMs           = 60'000;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionfilter
struct SubscriptionFilter
{
    OptBool                     toolsListChanged;
    OptBool                     promptsListChanged;
    OptBool                     resourcesListChanged;
    OptStrings                  resourceSubscriptions;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenrequestparams
struct SubscriptionsListenRequestParams
{
    RequestMetaObject           _meta;
    SubscriptionFilter          notifications;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenresultmetaobject
struct SubscriptionsListenResultMetaObject
{
    Implementation              serverInfo;     // “io.modelcontextprotocol/serverInfo”?: Implementation;
    RequestId                   subscriptionId; // “io.modelcontextprotocol/subscriptionId”: RequestId;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenresult
struct SubscriptionsListenResult
{
    ResultType                  resultType      = ResultType::complete;
    SubscriptionsListenResultMetaObject _meta;
    // TODO [key: string]: unknown;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Resource,                            icons, name, title, uri, uriTemplate, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListResourcesResultOut,              _meta, resultType, nextCursor, ttlMs, cacheScope, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListResourcesResultIn,               _meta, resultType, nextCursor, ttlMs, cacheScope, resources);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ReadResourceRequestParams,           _meta, inputResponses, requestState, uri);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ReadResourceResultOut,               _meta, resultType, ttlMs, cacheScope, contents);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ReadResourceResultIn,                _meta, resultType, ttlMs, cacheScope, contents);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListResourceTemplatesResultOut,      _meta, resultType, nextCursor, ttlMs, cacheScope, resourceTemplates);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListResourceTemplatesResultIn,       _meta, resultType, nextCursor, ttlMs, cacheScope, resourceTemplates);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SubscriptionFilter,                  toolsListChanged, promptsListChanged, resourcesListChanged, resourceSubscriptions);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SubscriptionsListenRequestParams,    _meta, notifications);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SubscriptionsListenResultMetaObject, serverInfo, subscriptionId);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SubscriptionsListenResult,           resultType, _meta);

ThorsAnvil_MakeOverride(ThorsAnvil::Nisse::MCP::Data::SubscriptionsListenResultMetaObject, {"serverInfo", "io.modelcontextprotocol/serverInfo"}, {"subscriptionId", "io.modelcontextprotocol/subscriptionId"});

#endif
