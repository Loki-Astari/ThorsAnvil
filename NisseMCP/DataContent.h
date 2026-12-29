#ifndef THORSANVIL_NISSE_MCP_DATA_CONTENT_H
#define THORSANVIL_NISSE_MCP_DATA_CONTENT_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include "ThorSerialize/JsonThor.h"
#include "ThorSerialize/Traits.h"
#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/CustomSerializer.h"

#include <string>
#include <variant>
#include <vector>
#include <functional>
#include <optional>
#include <map>

namespace ThorsAnvil::Nisse::MCP::Data
{
// https://modelcontextprotocol.io/specification/2026-07-28/schema#textcontent
struct TextContent
{
    //Content         type;   // => Always text
    std::string         text;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::TextContent, text);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#imagecontent
struct ImageContent
{
    //Content         type;   // => Always image
    std::string         data;
    std::string         mimeType;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ImageContent, image);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#audiocontent
struct AudioContent
{
    // Content         type;   // => Always audio
    std::string         data;
    std::string         mimeType;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::AudioContent, audio);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#resourcelink
struct ResourceLink
{
    // Content         type;    // => Always resource_link
    OptIcons            icons;
    std::string         name;
    OptString           title;
    std::string         uri;
    OptString           description;
    OptString           mimeType;
    OptAnnotations      annotations;
    OptLong             size;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ResourceLink, resource_link);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#embeddedresource
struct EmbeddedResource
{
    //Content         type; // => Always resource
    TextBlobResourceContent    resource;
    OptAnnotations      annotations;
    OptMetaObject /*veraoff*/       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::EmbeddedResource, resource);
    ThorsAnvil_TypeFieldName(type);
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#contentblock
using ContentBlock = std::variant<TextContent, ImageContent, AudioContent, ResourceLink, EmbeddedResource>;
using ContentBlocks = std::vector<ContentBlock>;

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#elicitresult
enum ElicitResultAction {Accept, Decline, Cancel};
struct ElicitResult
{
    ElicitResultAction      action;
    OptMapPODValue          content;
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#toolusecontent
struct ToolUseContent
{
    // Content                          type: “tool_use”;
    std::string                         id;
    std::string                         name;
    std::map<std::string, JSONObject>   input;
    OptMetaObject                       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ToolUseContent, tool_use);
    ThorsAnvil_TypeFieldName(type);
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#toolresultcontent
struct ToolResultContent
{
    // Content                          type: “tool_result”;
    std::string                         toolUseId;
    ContentBlocks                       content;
    OptJSONObject                       structuredContent;
    OptBool                             isError;
    OptMetaObject                       _meta;
    ThorsAnvil_VariantSerializerWithName(ThorsAnvil::Nisse::MCP::Data::ToolResultContent, tool_result);
    ThorsAnvil_TypeFieldName(type);
};
// https://modelcontextprotocol.io/specification/2026-07-28/schema#samplingmessagecontentblock
using SamplingMessageContentBlock  = std::variant<TextContent, ImageContent, AudioContent, ToolUseContent, ToolResultContent>;
using SamplingMessageContentBlocks = std::vector<SamplingMessageContentBlock>;

using CreateMessageResultContent = std::variant<SamplingMessageContentBlock, SamplingMessageContentBlocks>;
struct CreateMessageResultContentSerialize: public ThorsAnvil::Serialize::SerializeVariant<CreateMessageResultContent>
{
    public:
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, CreateMessageResultContent& object)
        {
            ThorsAnvil::Serialize::ParserToken token = parser.getToken();
            parser.pushBackToken(token);

            if (token == ThorsAnvil::Serialize::ParserToken::ArrayStart) {
                readCustomObject<SamplingMessageContentBlocks, ThorsAnvil::Serialize::TraitType::Array>(parent, parser, object);
            }
            else {
                readCustomObject<SamplingMessageContentBlock, ThorsAnvil::Serialize::TraitType::Variant>(parent, parser, object);
            }
        }
};

// https://modelcontextprotocol.io/specification/2026-07-28/schema#createmessageresult
struct CreateMessageResult
{
    std::string                         model;
    OptString                           stopReason;
    Role                                role;
    CreateMessageResultContent          content;
    OptMetaObject                       _meta;
};

// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#root
struct ListRootResultRoot
{
    std::string                         uri;
    OptString                           name;
    OptMetaObject                       _meta;
};
using ListRootResultRoots = std::vector<ListRootResultRoot>;
// https://modelcontextprotocol.io/specification/2026-07-28/schema#listrootsresult
struct ListRootsResult
{
    ListRootResultRoots                 roots;
};
// ---------------------------------------------------------------------------------------------------------
// =========================================================================================================
// ---------------------------------------------------------------------------------------------------------
// https://modelcontextprotocol.io/specification/2026-07-28/schema#inputresponses
using InputResponseRequestVariant = std::variant<ElicitResult, CreateMessageResult, ListRootsResult>;
struct InputResponseRequest: public InputResponseRequestVariant
{
    public:
        using InputResponseRequestVariant::variant;
        using InputResponseRequestVariant::emplace;
        using InputResponseRequestVariant::operator=;
};
struct InputResponseRequestSerialize: public ThorsAnvil::Serialize::SerializeVariant<InputResponseRequest>
{
    public:
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, InputResponseRequest& object)
        {
            std::streampos                     pos    = parser.tellg();
            ThorsAnvil::Serialize::ParserToken token1 = parser.getToken();
            ThorsAnvil::Serialize::ParserToken token2 = parser.getToken();
            std::string                        key    = std::string{parser.getKey()};

            if (key == "content") {
                parser.ignoreValue(true);
                token2 = parser.getToken();
                key = parser.getKey();
            }

            parser.pushBackToken(token2);
            parser.pushBackToken(token1);
            parser.seekg(pos);

            if (token1 != ThorsAnvil::Serialize::ParserToken::MapStart || token2 != ThorsAnvil::Serialize::ParserToken::Key) {
                throw std::runtime_error("Not MAP: Can't detect what the underlying object is");
            }

            if (key == "action") {
                readCustomObject<ElicitResult>(parent, parser, object);
            }
            else if (key == "model" || key == "stopReason" || key == "role" || key == "_meta") {
                readCustomObject<CreateMessageResult>(parent, parser, object);
            }
            else if (key == "roots") {
                readCustomObject<ListRootsResult>(parent, parser, object);
            }
            else {
                throw std::runtime_error("Unknown Field: Can't detect what the underlying object is");
            }
        }
};

using MapInputResponses = std::map<std::string, InputResponseRequest>;
struct InputResponses: public MapInputResponses
{
    using MapInputResponses::MapInputResponses;
    using MapInputResponses::begin;
    using MapInputResponses::end;
    using MapInputResponses::operator[];

    using value_type = MapInputResponses::value_type;

    template<typename Input>
    bool get(std::string const& index, std::function<bool(Input const&)>&& action) const
    {
        auto findIndex = find(index);
        if (findIndex == end()) {
            return false;
        }
        InputResponseRequest const&  data = findIndex->second;
        if (!std::holds_alternative<Input>(data)) {
            return false;
        }
        return action(std::get<Input>(data));
    }
};

using OptInputResponses = std::optional<InputResponses>;
}

ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::TextContent,                 text, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ImageContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::AudioContent,                data, mimeType, annotations, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ResourceLink,                icons, name, title, uri, description, mimeType, annotations, size, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::EmbeddedResource,            resource, annotations, _meta);

// Elicit
// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ElicitResult,                action, content);

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::ElicitResultAction,        "accept", "decline", "cancel");

// CreateMessage
// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ToolUseContent,              id, name, input, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ToolResultContent,           toolUseId, content, structuredContent, isError, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::CreateMessageResult,         model, stopReason, role, content, _meta);

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::CreateMessageResultContent, ThorsAnvil::Nisse::MCP::Data::CreateMessageResultContentSerialize);

// ListRoot
// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListRootResultRoot,          uri, name, _meta);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::Data::ListRootsResult,             roots);

// Input
// ---------------------------------------------------------------------------------------------------------
ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::InputResponseRequest, ThorsAnvil::Nisse::MCP::Data::InputResponseRequestSerialize);

namespace ThorsAnvil::Serialize
{
template<>
class Traits<ThorsAnvil::Nisse::MCP::Data::InputResponses>: public MapLike<ThorsAnvil::Nisse::MCP::Data::InputResponses, ThorsAnvil::Nisse::MCP::Data::InputResponseRequest>
{
    public:
        static constexpr TraitType type = TraitType::Map;

        class Members
        {
            public:
                constexpr Members(){}
                void operator()(PrinterInterface& printer, ThorsAnvil::Nisse::MCP::Data::InputResponses const& object) const
                {
                    PutValueType<ThorsAnvil::Nisse::MCP::Data::InputResponseRequest>     valuePutter(printer);
                    for (auto const& loop: object)
                    {
                        printer.addKey(loop.first);
                        valuePutter.putValue(loop.second);
                    }
                }
                void operator()(ParserInterface& parser, std::string const& key, ThorsAnvil::Nisse::MCP::Data::InputResponses& object) const
                {
                    ThorsAnvil::Nisse::MCP::Data::InputResponseRequest&                  data = object[key];
                    GetValueType<ThorsAnvil::Nisse::MCP::Data::InputResponseRequest>     valueGetter(parser, data);
                }
        };

        static Members const& getMembers()
        {
            static constexpr Members    memberExtractor;
            return memberExtractor;
        }
};
}

#endif
