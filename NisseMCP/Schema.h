#ifndef THORSANVIL_NISSE_MCP_SCHEMA_H
#define THORSANVIL_NISSE_MCP_SCHEMA_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "PODValue.h"

#include <string>
#include <utility>

namespace ThorsAnvil::Nisse::MCP
{

class Schema;
class Zod
{
    std::string         name;
    bool                required;
    Data::Property      prop;

    template<typename ListResult, typename ListInput>
    ListResult buildList(ListInput list)
    {
        ListResult  result;
        result.reserve(std::size(list));

        for (auto& value: list) {
            result.emplace_back(value);
        }
        return result;
    }

    friend class Schema;
    public:
        Zod(std::string name, Data::OptPODType type = {})
            : name{std::move(name)}
            , required{false}
            , prop{.type = type}
        {}
        Zod&& isRequired()                          &&{required = true;                     return std::move(*this);}
        Zod&& description(std::string d)            &&{prop.description = std::move(d);     return std::move(*this);}
        Zod&& defaultValue(Data::PODValue d)        &&{prop.defaultValue = std::move(d);    return std::move(*this);}
        Zod&& defaultArray(Data::ListPODValue dl)   &&{prop.defaultArray = std::move(dl);   return std::move(*this);}
        Zod&& enumValue(ListString v)               &&{prop.enumValue = std::move(v);       return std::move(*this);}
        Zod&& enumName(ListString v)                &&{prop.enumNames = std::move(v);       return std::move(*this);}
        Zod&& minimum(long m)                       &&{prop.minimum = m;                    return std::move(*this);}
        Zod&& minItems(long m)                      &&{prop.minItems = m;                   return std::move(*this);}
        Zod&& maximum(long m)                       &&{prop.maximum = m;                    return std::move(*this);}
        Zod&& maxItems(long m)                      &&{prop.maxItems = m;                   return std::move(*this);}
        Zod&& maxLength(long m)                     &&{prop.maxLength = m;                  return std::move(*this);}
        Zod&& format(Data::StringFormat f)          &&{prop.format = f;                     return std::move(*this);}
        Zod&& xMCPHeader(std::string h)             &&{prop.xMCPHeader = std::move(h);      return std::move(*this);}
        Zod&& items(Data::PODType type, OptStrings enumValue, Data::OptValueOptions anyOf = {}) &&{prop.items = Data::SubProperty{type, std::move(enumValue), std::move(anyOf)}; return std::move(*this);}
        Zod&& meta(Data::MetaInfo m)                &&{prop.meta = std::move(m);            return std::move(*this);}
        Zod&& title(std::string t)                  &&{prop.title = std::move(t);           return std::move(*this);}
        Zod&& anyOf(Data::SubProperties list)       &&{prop.anyOf = std::move(list);        return std::move(*this);}
        Zod&& oneOf(Data::ValueOptions list)        &&{prop.oneOf = std::move(list);        return std::move(*this);}
        // Extended helper.
        Zod&& range(long m1, long m2)               &&{prop.minimum = m1;prop.maximum = m2; return std::move(*this);}
        Zod&& items(Data::PODType t)                &&{prop.items = Data::SubProperty{.type = t};                   return std::move(*this);}
        Zod&& anyOf(Data::ListPODType list)         &&{prop.anyOf = buildList<Data::SubProperties>(std::move(list));return std::move(*this);}
        Zod&& oneOf(Data::ListValueOption list)     &&{prop.oneOf = buildList<Data::ValueOptions>(std::move(list)); return std::move(*this);}
};
class Schema
{
    std::string             schemaUrl;              //   = "https://json-schema.org/draft/2020-12/schema";
    Data::OptPODType        type;
    OptBool                 additionalProperties;
    Strings                 required;
    Data::Properties        properties;
    public:
        Schema(std::string s);
        Schema();
        Schema&&     allowAdditionalProperties(bool v)       &&;
        Schema&&     addProperty(Zod&& z)                    &&;
        Schema&&     setOutputType(Data::PODType type)       &&;

        operator Data::InputSchema() const;
        operator Data::OutputSchema() const;
        operator Data::RequestSchema() const;
};

}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "Schema.source"
#endif

#endif
