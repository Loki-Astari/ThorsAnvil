#ifndef THORSANVIL_NISSE_MCP_DATA_PROMPT_H
#define THORSANVIL_NISSE_MCP_DATA_PROMPT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <vector>
#include <optional>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Data
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptmessage
struct PromptMessage
{
    Role                        role            = Role::user;
    ContentBlock                content;
};
using PromptMessages  = std::vector<PromptMessage>;

template<typename T>
struct IsPromptMessage: std::bool_constant<std::is_same_v<std::decay_t<T>, PromptMessage>>
{};
using RangePromptMessage = RangeLink<IsPromptMessage>;


// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptargument
struct PromptArgument
{
    std::string                 name;
    OptString                   title;
    OptString                   description;
    OptBool                     required;
};
using PromptArguments     = std::vector<PromptArgument>;
using OptPromptArguments  = std::optional<PromptArguments>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompt
struct Prompt
{
    std::string                 name;
    OptString                   title;
    OptString                   description;
    OptIcons                    icons;
    OptPromptArguments          arguments;
    OptMetaObject               _meta;
};
using Prompts = std::vector<Prompt>;
using RefPrompts = std::vector<Ref<Prompt>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#listpromptsresult
struct ListPromptsResultOut
{
    RefPrompts                  prompts;
    ResultType                  resultType          = ResultType::complete;
    OptString                   nextCursor;
    CacheScope                  cacheScope          = CacheScope::Public;
    long                        ttlMs               = 60'000;
    OptCRefResultMetaObject     _meta;
    // TODO [key: string]: unknown;
};
struct ListPromptsResultIn
{
    Prompts                     prompts;
    ResultType                  resultType          = ResultType::complete;
    OptString                   nextCursor;
    CacheScope                  cacheScope          = CacheScope::Public;
    long                        ttlMs               = 60'000;
    OptResultMetaObject         _meta;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptresult
// This version is for output. It does not hold any storage.
struct GetPromptResultOut
{
    OptCRefResultMetaObject     _meta;
    ResultType                  resultType          = ResultType::complete;
    OptStringView               description;
    RangePromptMessage          messages;
    // TODO [key: string]: unknown;
};
// This version is for input. It allocates storage as required.
struct GetPromptResultIn
{
    OptResultMetaObject         _meta;
    ResultType                  resultType          = ResultType::complete;
    OptString                   description;
    PromptMessages              messages;
    // TODO [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#getpromptrequestparams
struct GetPromptRequestParams
{
    RequestMetaObject           _meta;
    OptInputResponses           inputResponses;
    OptString                   requestState;
    std::string                 name;
    OptArgumentValues           arguments;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::PromptMessage,               role, content);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::PromptArgument,              name, title, description, required);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Prompt,                      name, title, description, icons, arguments, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListPromptsResultOut,        _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListPromptsResultIn,         _meta, resultType, prompts, nextCursor, ttlMs, cacheScope);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::GetPromptResultOut,          _meta, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::GetPromptResultIn,           _meta, resultType, description, messages);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::GetPromptRequestParams,      _meta, inputResponses, requestState, name, arguments);

#endif
