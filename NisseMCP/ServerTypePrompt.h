#ifndef THORSANVIL_NISSE_MCP_SERVER_TYPE_PROMPT_H
#define THORSANVIL_NISSE_MCP_SERVER_TYPE_PROMPT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "DataCompletion.h"
#include "ActionPrompt.h"
#include "Reactor.h"
#include "ServerTypeCompletion.h"

#include <string>
#include <string_view>
#include <initializer_list>
#include <utility>
#include <ranges>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::ServerType
{
class PromptActionTransport
{
    ActionTransport<Action::PromptGet>&     transport;
    Data::OptCRefResultMetaObject           responseMeta;
    Data::ResultType                        responseResultType;
    OptString                               responseDescription;
    public:
        PromptActionTransport(Data::OptResultMetaObject& meta, ActionTransport<Action::PromptGet>& transport)
            : transport{transport}
            , responseMeta{meta}
            , responseResultType{Data::ResultType::complete}
        {}
        void meta(Data::ResultMetaObject const& meta)   {responseMeta = meta;}
        void resultType(Data::ResultType type)          {responseResultType = type;}
        void description(std::string_view str)          {responseDescription = str;}

        template<std::ranges::input_range R>
        requires std::convertible_to<std::ranges::range_value_t<R>, Data::PromptMessage>
        void sendResponse(R promptMessages)
        {
            transport.sendResponse(Data::GetPromptResultOut{responseMeta, responseResultType, responseDescription, promptMessages});
        }
        void sendResponse(Data::PromptMessage const& promptMessage) {sendResponse(std::initializer_list<Data::PromptMessage>{promptMessage});}
        void sendResponse()                                         {sendResponse(std::initializer_list<Data::PromptMessage>{});}

        template<typename Param>
        requires std::is_same_v<Param, Data::ElicitRequestParams>
              || std::is_same_v<Param, Data::CreateMessageRequestParams>
              || std::is_same_v<Param, Data::ListRootsRequestParams>
        void sendInputRequest(std::string name, Param param)
        {
            transport.sendInputRequest(responseMeta, {}, std::move(name), std::move(param));
        }
};
class Prompt: public Data::Prompt
{
    public:
        virtual ~Prompt()   {}
        virtual void execute(PromptActionTransport& transport, Data::ArgumentValues const& arguments) const = 0;
        virtual bool hasCompletion() const {return false;}
        virtual void complete(Data::PromptReference const&, Data::CompleteRequestParams&, ServerType::CompletionActionTransport&) {}
};
}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "ServerTypePrompt.source"
#endif

#endif
