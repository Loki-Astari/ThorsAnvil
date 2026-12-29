#ifndef THORSANVIL_NISSE_MCP_DATA_TOOL_H
#define THORSANVIL_NISSE_MCP_DATA_TOOL_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"
#include "PODValue.h"
#include "MapPODValue.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <vector>
#include <map>
#include <initializer_list>
#include <tuple>
#include <optional>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Data
{

template<typename T>
struct IsContentBlock: std::bool_constant<std::is_same_v<std::decay_t<T>, ContentBlock>>
{};
using RangeContentBlock = RangeLink<IsContentBlock>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#toolannotations
struct ToolAnnotations
{
    OptString               title;
    OptBool                 readOnlyHint;
    OptBool                 destructiveHint;
    OptBool                 idempotentHint;
    OptBool                 openWorldHint;
};
using OptToolAnnotations = std::optional<ToolAnnotations>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#tool
struct Tool
{
    OptIcons                icons;
    std::string             name;
    OptString               title;
    OptString               description;
    InputSchema             inputSchema;
    OptOutputSchema         outputSchema;
    OptToolAnnotations      annotations;
    OptMetaObject           _meta;
};
using Tools = std::vector<Tool>;
using OptTools = std::optional<Tools>;
using RefTools = std::vector<Ref<Tool>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listtoolsresult
struct ListToolsResultOut
{
    RefTools                tools;
    ResultType              resultType      = ResultType::complete;
    OptString               nextCursor;
    CacheScope              cacheScope      = CacheScope::Public;
    long                    ttlMs           = 60'0000;
    OptCRefResultMetaObject _meta;
    // TODO [key: string]: unknown;
};
struct ListToolsResultIn
{
    Tools                   tools;
    ResultType              resultType      = ResultType::complete;
    OptString               nextCursor;
    CacheScope              cacheScope      = CacheScope::Public;
    long                    ttlMs           = 60'000;
    OptResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolrequestparams
struct CallToolRequestParams
{
    RequestMetaObject       _meta;
    OptInputResponses       inputResponses;
    OptString               requestState;
    std::string             name;
    OptMapPODValue          arguments;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#calltoolresult
// Output (does not store data) with no structured data.
struct CallToolResultOut
{
    OptCRefResultMetaObject _meta;
    ResultType              resultType      = ResultType::complete;
    RangeContentBlock       content;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};
// Output (does not store data) with structured data.
template<typename T>
struct CallToolStructuredResultOut
{
    OptCRefResultMetaObject _meta;
    ResultType              resultType      = ResultType::complete;
    RangeContentBlock       content;
    CRef<T>                 structuredContent;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};
// Input (allocates storage) will read data from input stream.
struct CallToolResultIn
{
    OptResultMetaObject     _meta;
    ResultType              resultType      = ResultType::complete;
    ContentBlocks           content;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};
template<typename T>
struct CallToolStructuredResultIn
{
    OptResultMetaObject     _meta;
    ResultType              resultType      = ResultType::complete;
    ContentBlocks           content;
    T                       structuredContent;
    OptBool                 isError;
    // TODO [key: string]: unknown;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ToolAnnotations,                         title, readOnlyHint, destructiveHint, idempotentHint, openWorldHint);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Tool,                                    icons, name, title, description, inputSchema, outputSchema, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListToolsResultOut,                      tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListToolsResultIn,                       tools, resultType, nextCursor, cacheScope, ttlMs, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolRequestParams,                   _meta, inputResponses, requestState, name, arguments);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolResultOut,                       _meta, resultType, content, isError);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CallToolResultIn,                        _meta, resultType, content, isError);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::CallToolStructuredResultIn,  _meta, resultType, content, structuredContent, isError);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::Data::CallToolStructuredResultOut, _meta, resultType, content, structuredContent, isError);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::StringFormat, "none", "uri", "email", "date", "date-time");

#endif
