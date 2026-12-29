#ifndef THORSANVIL_NISSE_MCP_DATA_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_DATA_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/Traits.h"

#include <optional>

namespace ThorsAnvil::Nisse::MCP::Data
{

struct CapabilityEmpty
{
    CapabilityEmpty(bool = false)
    {}
};
struct CapabilityList
{
    CapabilityList(OptBool listChanged = {})
        : listChanged{listChanged}
    {}
    OptBool                     listChanged;
};
struct CapabilityResource
{
    CapabilityResource(OptBool listChanged = {}, OptBool subscribe = {})
        : listChanged{listChanged}
        , subscribe{subscribe}
    {}
    OptBool                     listChanged;
    OptBool                     subscribe;
};
using OptCapabilityEmpty = std::optional<CapabilityEmpty>;
using OptCapabilityList = std::optional<CapabilityList>;
using OptCapabilityResource = std::optional<CapabilityResource>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#servercapabilities
struct ServerCapabilities
{
    // experimental?        { [key: string]: JSONObject };
    // logging?             JSONObject;
    // completions?         JSONObject;
    OptCapabilityList           prompts;
    OptCapabilityList           tools;
    OptCapabilityResource       resources;
    OptCapabilityEmpty          completions;
    // extensions?          { [key: string]: JSONObject };
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#discoverresult
struct DiscoverResultOut
{
    ResultType                  resultType          = ResultType::complete;
    CRefVersions                supportedVersions;
    ServerCapabilities          capabilities;
    OptResultMetaObject         _meta;
    OptStringView               instructions;
    long                        ttlMs               = 60'000;
    CacheScope                  cacheScope          = CacheScope::Public;
    //  TODO [key: string]: unknown;
};
struct DiscoverResultIn
{
    // Variant used on the client end to decode the result.
    ResultType                  resultType          = ResultType::complete;
    Versions                    supportedVersions;
    ServerCapabilities          capabilities;
    OptResultMetaObject         _meta;
    OptString                   instructions;
    long                        ttlMs               = 60'000;
    CacheScope                  cacheScope          = CacheScope::Public;
    //  TODO [key: string]: unknown;
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#requestparams
struct RequestParams
{
    RequestMetaObject           _meta;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CapabilityEmpty);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CapabilityList,      listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CapabilityResource,  subscribe, listChanged);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ServerCapabilities,  prompts, tools, resources, completions);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::RequestParams,       _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::DiscoverResultOut,   resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::DiscoverResultIn,    resultType, supportedVersions, capabilities, _meta, instructions, ttlMs, cacheScope);

#endif
