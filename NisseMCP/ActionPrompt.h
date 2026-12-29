#ifndef THORSANVIL_NISSE_MCP_ACTION_PROMPT_H
#define THORSANVIL_NISSE_MCP_ACTION_PROMPT_H

#include "NisseMCPConfig.h"
#include "Action.h"
#include "DataPrompt.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Flist
struct PromptList
{
    ACTION_METHOD(prompts/list)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListPromptsResultOut;
    using ClientResponse    = Data::ListPromptsResultIn;
    using List              = Data::Prompt;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#prompts%2Fget
struct PromptGet
{
    ACTION_METHOD(prompts/get)
    static bool constexpr    inputRequestValid{true};
    using Request           = Data::GetPromptRequestParams;
    using Response          = Data::GetPromptResultOut;     // Data::InputRequiredResult
    using ClientResponse    = Data::GetPromptResultIn;      // Data::InputRequiredResult
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fprompts%2Flist_changed
struct PromptListChangedNotification
{
    ACTION_METHOD(notifications/prompts/list_changed)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::NotificationParams;
    // Notification no response
};

}

#endif
