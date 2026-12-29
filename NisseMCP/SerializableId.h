#ifndef THORSANVIL_NISSE_MCP_SERIALIZABLE_ID
#define THORSANVIL_NISSE_MCP_SERIALIZABLE_ID

#include "NisseMCPConfig.h"

#include <ThorSerialize/JsonThor.h>
#include <ThorSerialize/CustomSerializer.h>

#include <string>
#include <variant>
#include <optional>
#include <ostream>
#include <stdexcept>

namespace ThorsAnvil::Nisse::MCP
{

// An object that can be a String / Number
struct SerializableId: public std::variant<std::string, long>
{
    struct StreamSerializableId
    {
        std::ostream& stream;
        StreamSerializableId(std::ostream& stream): stream{stream} {}

        template<typename T>
        std::ostream& operator()(T const& data)  const {return stream << data;}
    };
    using std::variant<std::string, long>::variant;
    friend std::ostream& operator<<(std::ostream& stream, SerializableId const& value)
    {
        return std::visit(StreamSerializableId{stream}, value);
    }
};
using OptSerializableId             = std::optional<SerializableId>;


class IdSerializer: public ThorsAnvil::Serialize::SerializeVariant<SerializableId>
{
    public:
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, SerializableId& object)
        {
            auto token = parser.getToken();
            if (token != ThorsAnvil::Serialize::ParserToken::Value) {
                ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected Value! Got: ", ThorsAnvil::Serialize::jsonExporter(token));
            }
            switch (parser.peekType())
            {
                case ThorsAnvil::Serialize::ValueType::Number:  readCustomValue<long>(parent, parser, object);          break;
                case ThorsAnvil::Serialize::ValueType::String:  readCustomValue<std::string>(parent, parser, object);   break;
                default:
                    ThorsLogAndThrowDebug(std::runtime_error, "ThorsAnvil::Nisse::MCP::IdSerializer", "readCustom", "Expected integer or string for id");
            }
        }
};

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::SerializableId,                ThorsAnvil::Nisse::MCP::IdSerializer);

#endif
