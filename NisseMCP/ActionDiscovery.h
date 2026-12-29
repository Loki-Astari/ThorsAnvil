#ifndef THORSANVIL_NISSE_MCP_ACTION_DISCOVERY_H
#define THORSANVIL_NISSE_MCP_ACTION_DISCOVERY_H

#include "NisseMCPConfig.h"
#include "Action.h"
#include "DataDiscovery.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#server%2Fdiscover
struct DiscoverRequest
{
    ACTION_METHOD(server/discover)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::RequestParams;
    using Response          = Data::DiscoverResultOut;
    using ClientResponse    = Data::DiscoverResultIn;
};

}

#endif
