#ifndef THORSANVIL_NISSE_MCP_ACTION_RESOURCE_H
#define THORSANVIL_NISSE_MCP_ACTION_RESOURCE_H

#include "NisseMCPConfig.h"
#include "Action.h"
#include "DataResource.h"

#include <string>

namespace ThorsAnvil::Nisse::MCP::Action
{

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Flist
struct ResourceList
{
    ACTION_METHOD(resources/list)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListResourcesResultOut;
    using ClientResponse    = Data::ListResourcesResultIn;
    using List              = Data::Resource;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Fread
struct ResourceRead
{
    ACTION_METHOD(resources/read)
    static bool constexpr    inputRequestValid{true};
    using Request           = Data::ReadResourceRequestParams;
    using Response          = Data::ReadResourceResultOut;  // Data::InputRequiredResult
    using ClientResponse    = Data::ReadResourceResultIn;   // Data::InputRequiredResult
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resources%2Ftemplates%2Flist
struct ResourceTemplatesList
{
    ACTION_METHOD(resources/templates/list)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::PaginatedRequestParams;
    using Response          = Data::ListResourceTemplatesResultOut;
    using ClientResponse    = Data::ListResourceTemplatesResultIn;
    using List              = Data::Resource;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#notifications%2Fresources%2Flist_changed
struct ResourceListChangedNotification
{
    ACTION_METHOD(notifications/resources/list_changed)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::NotificationParams;
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#subscriptionslistenrequest
struct SubscriptionsListen
{
    ACTION_METHOD(subscriptions/listen)
    static bool constexpr    inputRequestValid{false};
    using Request           = Data::SubscriptionsListenRequestParams;
    using Response          = Data::SubscriptionsListenResult;
};

}

#endif
