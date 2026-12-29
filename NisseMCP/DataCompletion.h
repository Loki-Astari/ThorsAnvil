#ifndef THORSANVIL_NISSE_MCP_DATA_COMPLETION_H
#define THORSANVIL_NISSE_MCP_DATA_COMPLETION_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "RangeLink.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <variant>
#include <optional>

namespace ThorsAnvil::Nisse::MCP::Data
{
// https://modelcontextprotocol.io/specification/2026-07-28/schema#promptreference
struct PromptReference
{
    // type: “ref/prompt”;
    std::string             name;
    OptString               title;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::PromptReference, ref/prompt);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resourcetemplatereference
struct ResourceTemplateReference
{
    // type: “ref/resource”;
    std::string             uri;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ResourceTemplateReference, ref/resource);
    ThorsAnvil_TypeFieldName(type);
};

using CompletionReference = std::variant<PromptReference, ResourceTemplateReference>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#completerequestparams
struct Context
{
    OptMapString            arguments;
};
using OptContext = std::optional<Context>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#completerequestparams-argument
struct Argument
{
    std::string             name;
    std::string             value;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#completerequestparams
struct CompleteRequestParams
{
    RequestMetaObject       _meta;
    CompletionReference     ref;

    Argument                argument;
    OptContext              context;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#completeresult
struct Completion
{
    Strings                 values;
    OptLong                 total;
    OptBool                 hasMore;
};
struct CompletionOut
{
    RangeString             values;
    OptLong                 total;
    OptBool                 hasMore;
};
// Used for output by the server. (Pass output by reference so we don't copy it)
struct CompleteResultOut
{
    OptCRefResultMetaObject _meta;
    ResultType              resultType      = ResultType::complete;
    CompletionOut           completion;
    // TODO [key: string]: unknown;
};
// Used for input by client (as it needs storage).
struct CompleteResultIn
{
    OptResultMetaObject     _meta;
    ResultType              resultType      = ResultType::complete;
    Completion              completion;
    // TODO [key: string]: unknown;
};

}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::PromptReference,             name, title);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ResourceTemplateReference,   uri);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Argument,                    name, value);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Context,                     arguments);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CompleteRequestParams,       _meta, ref, argument, context);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::Completion,                  values, total, hasMore);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CompletionOut,               values, total, hasMore);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CompleteResultOut,           _meta, resultType, completion);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CompleteResultIn,            _meta, resultType, completion);


#endif
