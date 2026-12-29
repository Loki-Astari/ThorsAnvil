#ifndef THORSANVIL_NISSE_MCP_DATA_INPUT_H
#define THORSANVIL_NISSE_MCP_DATA_INPUT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataContent.h"
#include "DataTool.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <vector>
#include <optional>
#include <utility>

namespace ThorsAnvil::Nisse::MCP::Data
{
enum ElicitMode {Form, Url};
using OptElicitMode = std::optional<ElicitMode>;

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitrequestparams
struct ElicitRequest;
struct ElicitRequestParams
{
    // For a Form   => mode is optional if it exists the value is "Form"
    //              => requestedSchema is required.
    // For a URL:   => mode is required and is Url
    //              => url is required.
    ElicitRequestParams(bool addMode, std::string message, RequestSchema schema)
        : mode{addMode ? ElicitMode::Form : OptElicitMode{}}
        , message{std:: move(message)}
        , requestedSchema{std::move(schema)}
        , url{}
    {}
    ElicitRequestParams(std::string message, RequestSchema schema)
        : ElicitRequestParams(false, std::move(message), std::move(schema))
    {}
    ElicitRequestParams(std::string message, std::string url)
        : mode{ElicitMode::Url}
        , message{std::move(message)}
        , requestedSchema{}
        , url{std::move(url)}
    {}
    OptElicitMode               mode;
    std::string                 message;
    OptRequestSchema            requestedSchema;
    OptString                   url;

    using Request = ElicitRequest;
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitrequest
struct ElicitRequest
{
    //      method: “elicitation/create”;
    ElicitRequestParams         params;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ElicitRequest, elicitation/create);
    ThorsAnvil_TypeFieldName(method);
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#samplingmessage
struct SamplingMessage
{
    Role                            role;
    CreateMessageResultContent      content;
    OptMetaObject                   _meta;
};
using SamplingMessages = std::vector<SamplingMessage>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#modelhint
struct ModelHint
{
    OptString                       name;
};
using ModelHints = std::vector<ModelHint>;
using OptModelHints = std::optional<ModelHints>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#modelpreferences
struct ModelPreference
{
    OptModelHints                   hints;
    OptDouble                       costPriority;
    OptDouble                       speedPriority;
    OptDouble                       intelligencePriority;
};
using OptModelPreference = std::optional<ModelPreference>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#toolchoice
enum ToolChoiceMode {NoTools, Required, Auto};
using OptToolChoiceMode = std::optional<ToolChoiceMode>;
struct ToolChoice
{
    OptToolChoiceMode  mode;
};
using OptToolChoice = std::optional<ToolChoice>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#createmessagerequestparams
enum CreateMessageRequestContext {NoServer, ThisServer, AllServers};
using OptCreateMessageRequestContext = std::optional<CreateMessageRequestContext>;

struct CreateMessageRequest;
struct CreateMessageRequestParams
{
    SamplingMessages                messages;
    OptModelPreference              modelPreferences;
    OptString                       systemPrompt;
    OptCreateMessageRequestContext  includeContext;
    OptDouble                       temperature;
    long                            maxTokens;
    OptStrings                      stopSequences;
    OptJSONObject                   metadata;
    OptTools                        tools;
    OptToolChoice                   toolChoice;

    using Request = CreateMessageRequest;
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#createmessagerequest
struct CreateMessageRequest
{
    //      method: “sampling/createMessage”;
    CreateMessageRequestParams      params;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::CreateMessageRequest, sampling/createMessage);
    ThorsAnvil_TypeFieldName(method);
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#listrootsrequest
struct ListRootsRequest;
struct ListRootsRequestParams
{
    OptMetaObject               _meta;

    using Request = ListRootsRequest;
};
using OptListRootsRequestParams = std::optional<ListRootsRequestParams>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#listrootsrequest
struct ListRootsRequest
{
    //      method: “roots/list”;
    ListRootsRequestParams      params;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ListRootsRequest, roots/list);
    ThorsAnvil_TypeFieldName(method);
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// using InputRequestParam = std::variant<ElicitParams, CreateMessageRequestParams>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputrequests
using InputRequest      = std::variant<ElicitRequest, CreateMessageRequest, ListRootsRequest>;
using InputRequests     = std::vector<std::pair<std::string, InputRequest>>;

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputrequiredresult
struct InputRequiredResult
{
    OptResultMetaObject         _meta;
    ResultType                  resultType;         // always: input_required
    InputRequests               inputRequests;
    OptString                   requestState;
    // [key: string]: unknown;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
// See DataCommon.h
}

// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ElicitRequestParams,             mode, message, requestedSchema, url);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ElicitRequest,                   params);
// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::SamplingMessage,                 role, content, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ModelHint,                       name);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ModelPreference,                 hints, costPriority, speedPriority, intelligencePriority);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ToolChoice,                      mode);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CreateMessageRequestParams,      messages, modelPreferences, systemPrompt, includeContext, temperature, maxTokens, stopSequences, metadata, tools, toolChoice);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CreateMessageRequest,            params);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::ToolChoiceMode,                "none", "required", "auto");
ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::CreateMessageRequestContext,   "none", "thisServer", "allServers");
// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListRootsRequestParams,          _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListRootsRequest,                params);
// ==============
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::InputRequiredResult,             _meta, resultType, inputRequests, requestState);


#endif
