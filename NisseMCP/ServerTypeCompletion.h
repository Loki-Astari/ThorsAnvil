#ifndef THORSANVIL_NISSE_MCP_SERVER_TYPE_COMPLETION_H
#define THORSANVIL_NISSE_MCP_SERVER_TYPE_COMPLETION_H

#include "NisseMCPConfig.h"
#include "ActionCompletion.h"
#include "Reactor.h"

#include <string>
#include <string_view>
#include <ranges>
#include <initializer_list>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class CompletionActionTransport
{
    ActionTransport<Action::CompletionComplete>&    transport;
    Data::OptCRefResultMetaObject                   responseMeta;
    Data::ResultType                                responseResultType;
    OptLong                                         responseTotal;
    OptBool                                         responseHasMore;

    public:
        CompletionActionTransport(Data::OptResultMetaObject& meta, ActionTransport<Action::CompletionComplete>& transport)
            : transport{transport}
            , responseMeta{meta}
            , responseResultType{Data::ResultType::complete}
        {}
        ~CompletionActionTransport()
        {
            if (!transport.hasReplied()) {
                transport.sendResponse(Data::CompleteResultOut{responseMeta, responseResultType, Data::CompletionOut{std::initializer_list<std::string>{}, responseTotal, responseHasMore}});
            }
        }
        void meta(Data::ResultMetaObject const& meta)   {responseMeta = meta;}
        void resultType(Data::ResultType type)          {responseResultType = type;}
        void total(long total)                          {responseTotal = total;}
        void hasMore(bool more)                         {responseHasMore = more;}

        template<std::ranges::input_range R>
        requires Data::IsStringLike<std::ranges::range_value_t<R>>::value
        void sendResponse(R promptMessages)
        {
            transport.sendResponse(Data::CompleteResultOut{responseMeta, responseResultType, Data::CompletionOut{promptMessages, responseTotal, responseHasMore}});
        }
        template<typename S>
        requires Data::IsStringLike<S>::value
        void sendResponse(S const& promptMessage)   {sendResponse(std::initializer_list<S>{promptMessage});}
        void sendResponse()                         {sendResponse(std::initializer_list<std::string_view>{});}

};
}

#endif
