#ifndef THORSANVIL_NISSE_MCP_POD_VALUE_H
#define THORSANVIL_NISSE_MCP_POD_VALUE_H

#include "NisseMCPConfig.h"
#include "Common.h"

#include "ThorSerialize/SerUtil.h"
#include "ThorSerialize/CustomSerializer.h"

#include <string>
#include <string_view>
#include <vector>
#include <initializer_list>
#include <optional>
#include <variant>
#include <utility>
#include <memory>
#include <ostream>
#include <ranges>
#include <format>

namespace ThorsAnvil::Nisse::MCP::Data
{

enum class PODType      {String, Boolean, Integer, Number, Array, Object, Null};
using OptPODType = std::optional<PODType>;
using PODTypes = std::vector<PODType>;
using ListPODType = std::initializer_list<PODType>;

enum StringFormat   {None, Uri, EMail, Date, DateTime};
using OptStringFormat = std::optional<StringFormat>;

using PODValueStorage = std::variant<std::string, bool, long, double, int*, JSONObject>;
class PODValueSerializer;
class PODValue
{
    friend class PODValueSerializer;
    PODType            type;
    PODValueStorage    value;

    public:
        PODValue();
        PODValue(PODValue const&)             = default;
        PODValue(PODValue&& c)          noexcept;
        PODValue& operator=(PODValue v) noexcept;
        void swap(PODValue& other)      noexcept;

        friend void swap(PODValue& lhs, PODValue& rhs)  {lhs.swap(rhs);}

        PODValue(std::string v)  : type{PODType::String},  value{std::move(v)} {}
        PODValue(char const* v)  : type{PODType::String},  value{std::move(v)} {}
        PODValue(bool v)         : type{PODType::Boolean}, value{v} {}
        PODValue(long v)         : type{PODType::Integer}, value{v} {}
        PODValue(double v)       : type{PODType::Number},  value{v} {}
        PODValue(std::nullptr_t) : type{PODType::Null},    value{nullptr} {}

        static PODValue scanJSON(std::string_view json);

        PODValue& operator=(std::string v)          {type = PODType::String;    value = std::move(v);return *this;}
        PODValue& operator=(char const* v)          {type = PODType::String;    value = std::move(v);return *this;}
        PODValue& operator=(bool v)                 {type = PODType::Boolean;   value = v;return *this;}
        PODValue& operator=(long v)                 {type = PODType::Integer;   value = v;return *this;}
        PODValue& operator=(double v)               {type = PODType::Number;    value = v;return *this;}
        PODValue& operator=(nullptr_t)              {type = PODType::Null;      value = nullptr;return *this;}

        bool operator==(PODValue const& rhs) const  {return type == rhs.type && value == rhs.value;}

        PODValueStorage&        getValue()          {return value;}
        PODValueStorage const&  getValue() const    {return value;}
        PODType                 getType()  const    {return type;}
        template<typename T>
        T const&                getData()  const&   {return std::get<T>(value);}
        template<typename T>
        T&&                     getData() &&        {return std::move(std::get<T>(value));}

        operator PODValueStorage&()                 {return value;}
        operator PODValueStorage const&() const     {return value;}
        operator std::string()  const               {return getData<std::string>();}
        operator bool()         const               {return getData<bool>();}
        // Special case: A long value can be converted to a double.
        //               Note: A double will not be converted to a long because of information loss.
        operator long()         const               {return getData<long>();}
        operator double()       const               {if (std::holds_alternative<long>(value)) {return getData<long>();}return getData<double>();}

        template<typename T>
        PODValue             value_or(T const& val)     const {return (type == PODType::Null) ? PODValue{val} : *this;}
        PODValue             value_or(PODValue&& val)   const {return (type == PODType::Null) ? std::move(val) : *this;}
        template<typename T>
        std::unique_ptr<T>   ptr_or_null()              const {return (type == PODType::Null) ? nullptr : std::make_unique<T>(getData<T>());}

    private:

        friend std::ostream& operator<<(std::ostream& stream, PODValue const& data)
        {
            switch (data.type)
            {
                case PODType::String:       return stream << data.getData<std::string>();
                case PODType::Boolean:      return stream << data.getData<bool>();
                case PODType::Integer:      return stream << data.getData<long>();
                case PODType::Number:       return stream << data.getData<double>();
                case PODType::Array:        return stream << data.getData<JSONObject>().getView();
                case PODType::Object:       return stream << data.getData<JSONObject>().getView();
                case PODType::Null:         return stream << "null";
            }
            return stream;
        }
};
using OptPODValue = std::optional<PODValue>;
using PODValues = std::vector<PODValue>;
using OptPODValues = std::optional<PODValues>;
using ListPODValue = std::initializer_list<PODValue>;

class PODValueSerializer: public ThorsAnvil::Serialize::SerializeVariant<PODValue, PODValueStorage>
{
    public:
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, PODValue& object);
};

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::PODValue, ThorsAnvil::Nisse::MCP::Data::PODValueSerializer);
ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Data::PODType, "string", "boolean", "integer", "number", "array", "object", "null");

namespace ThorsAnvil::Nisse::MCP::Data
{

inline std::string_view to_string_view(PODType type)
{
    return ThorsAnvil::Serialize::Traits<PODType>::getValues()[static_cast<int>(type)];
}

}

template<>
struct /**/ std::formatter<ThorsAnvil::Nisse::MCP::Data::PODValue, char>
{
    bool quoted = false;

    template<class ParseContext>
    constexpr ParseContext::iterator parse(ParseContext& ctx)
    {
        //throw std::runtime_error("ERORR: Trying to use std::formatter<ThorsAnvil::Nisse::MCP::Data::PODValue>::parse()");
        return ctx.begin();
    }

    template<class FmtContext>
    FmtContext::iterator format(ThorsAnvil::Nisse::MCP::Data::PODValue const& data, FmtContext& ctx) const
    {
        std::ostringstream out;
        out << data;
        return std::ranges::copy(std::move(out).str(), ctx.out()).out;
    }
};

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "PODValue.source"
#endif

#endif
