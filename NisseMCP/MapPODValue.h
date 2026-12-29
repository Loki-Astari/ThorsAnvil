#ifndef THORSANVIL_NISSE_MCP_MAP_POD_VALUE_H
#define THORSANVIL_NISSE_MCP_MAP_POD_VALUE_H

#include "NisseMCPConfig.h"
#include "PODValue.h"

#include <ThorSerialize/CustomSerializer.h>

#include <string>
#include <map>
#include <optional>

namespace ThorsAnvil::Nisse::MCP::Data
{

class MapPODValue;
using MapPODValueStorage = std::map<std::string, PODValue>;
using MapPODValueSerializer = ThorsAnvil::Serialize::SerializeSimpleCast<MapPODValue, MapPODValueStorage>;
class MapPODValue: private MapPODValueStorage
{
    friend MapPODValueSerializer;
    public:
        using MapPODValueStorage::MapPODValueStorage;
        using MapPODValueStorage::insert_or_assign;
        using MapPODValueStorage::find;
        using MapPODValueStorage::begin;
        using MapPODValueStorage::end;
        PODValue const& operator[](std::string const& index) const;
};

using OptMapPODValue = std::optional<MapPODValue>;

}

ThorsAnvil_MakeTraitCustomSerialize(ThorsAnvil::Nisse::MCP::Data::MapPODValue, ThorsAnvil::Nisse::MCP::Data::MapPODValueSerializer);

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "MapPODValue.source"
#endif

#endif
