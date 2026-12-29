#ifndef THORSANVIL_NISSE_MCP_ACTION_COMPLETION_H
#define THORSANVIL_NISSE_MCP_ACTION_COMPLETION_H

#include "NisseMCPConfig.h"
#include "Action.h"
#include "DataCompletion.h"


namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#completion/complete
struct CompletionComplete
{
    ACTION_METHOD(completion/complete);
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::CompleteRequestParams;
    using Response          = Data::CompleteResultOut;
    using ClientResponse    = Data::CompleteResultIn;
};

}

#endif
