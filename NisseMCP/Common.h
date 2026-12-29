#ifndef THORSANVIL_NISSE_MCP_COMMON_H
#define THORSANVIL_NISSE_MCP_COMMON_H

#include "NisseMCPConfig.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <string_view>
#include <vector>
#include <map>
#include <initializer_list>
#include <functional>
#include <optional>

// Type Name conventions followed.
//      Opt{X}              => std::optional<X>
//      {X}s                => std::vector<X>
//      List{X}             => std::initializer_list<X>
//      Map{X}              => std::map<std::string, X>
//      Ref{X}              => std::reference_wrapper<X>
//      CRef{X}             => std::reference_wrapper<const X>;
//      Range{X}            => RangeLink<X>

namespace ThorsAnvil::Nisse::MCP
{
    using namespace std::string_view_literals;

    template<typename T>
    using Ref               = std::reference_wrapper<T>;
    template<typename T>
    using CRef              = std::reference_wrapper<const T>;

    // Version Information.
    enum class Version {v2024_11_05, v2025_03_26, v2025_06_18, v2025_11_25, v2026_07_28};
    using Versions          = std::vector<Version>;
    using ListVersion       = std::initializer_list<Version>;
    using RefVersions       = Ref<Versions>;
    using CRefVersions      = CRef<Versions>;

    // String Variants
    using OptString         = std::optional<std::string>;
    using Strings           = std::vector<std::string>;
    using OptStrings        = std::optional<Strings>;
    using ListString        = std::initializer_list<std::string>;

    // StringView Variants
    using OptStringView     = std::optional<std::string_view>;
    using StringViews       = std::vector<std::string_view>;
    using ListStringView    = std::initializer_list<std::string_view>;
    using RefStringViews    = Ref<StringViews>;
    using CRefStringViews   = CRef<StringViews>;

    // POD Value vaiants.
    using OptBool           = std::optional<bool>;
    using OptLong           = std::optional<long>;
    using OptDouble         = std::optional<double>;

    using MapString         = std::map<std::string, std::string>;
    using OptMapString      = std::optional<MapString>;

    using JSONObject        = ThorsAnvil::Serialize::AnyBlock;
    using OptJSONObject     = std::optional<JSONObject>;
    using MapJSONObject     = std::map<std::string, JSONObject>;
    using OptMapJSONObject  = std::optional<MapJSONObject>;
}

ThorsAnvil_MakeEnumAlt(ThorsAnvil::Nisse::MCP::Version, "2024-11-05", "2025-03-26", "2025-06-18", "2025-11-25", "2026-07-28");

#endif
