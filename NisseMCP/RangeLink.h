#ifndef THORSANVIL_NISSE_MCP_RANGE_LINK_H
#define THORSANVIL_NISSE_MCP_RANGE_LINK_H

#include "NisseMCPConfig.h"

#include "ThorSerialize/SerUtil.h"

#include <string>
#include <string_view>
#include <stdexcept>
#include <utility>
#include <functional>
#include <ranges>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP::Data
{

/*
 * Element predicates that can be used as the ElementCheck of a RangeLink.
 * Each is a type trait: ElementCheck<T>::value is true if T is an acceptable
 * element type for the range.
 */
template<typename T>
struct AnyElement: std::true_type {};

template<typename T>
struct IsStringLike: std::bool_constant<
        std::is_same_v<std::decay_t<T>, std::string>      ||
        std::is_same_v<std::decay_t<T>, std::string_view> ||
        std::is_same_v<std::decay_t<T>, const char*>      ||
        std::is_same_v<std::decay_t<T>, char*>>
{};

template<typename R>
concept CharRange =
        ThorsAnvil::Serialize::SerializableRange<R>
    &&  std::same_as<std::remove_cv_t<std::ranges::range_value_t<R>>, char>;

template<typename R>
concept ContiguousCharRange =
        CharRange<R>
    &&  std::ranges::contiguous_range<R const>
    &&  std::ranges::sized_range<R const>;

/*
 * Allows you to store a std::range like object in another object without
 * having to know the exact range type at compile time.
 *
 * Useful for building libraries where the range type may be defined in the app.
 * And you don't need to templatise the containing class for any range.
 *
 * The range object is copied into the lambda (WriteFunc/SizeFunc) where
 * it is then used with by the Serialization library.
 *
 * ElementCheck is a type trait applied to the range's value type; construction
 * from a range whose elements fail the check is a compile time error.
 */
template<template<typename> class ElementCheck = AnyElement>
struct RangeLink
{
    using WriteFunc = std::function<void(ThorsAnvil::Serialize::Serializer& /*parent*/, ThorsAnvil::Serialize::PrinterInterface& /*printer*/)>;
    using SizeFunc  = std::function<std::size_t(ThorsAnvil::Serialize::PrinterInterface& /*printer*/)>;

    WriteFunc       writeFunc;
    SizeFunc        sizeFunc;

    // Note: writeFunc is declared (and thus initialized) before sizeFunc,
    //       so it copies range before sizeFunc moves from it.
    template<std::ranges::range Range>
    RangeLink(Range range)
        : writeFunc{[range](ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer)
                        {
                            if constexpr (CharRange<Range>) {
                                // Special handling for string like ranges.
                                write(printer, range);
                            }
                            else {
                                using Traits = ThorsAnvil::Serialize::Traits<Range>;
                                static auto constexpr type = Traits::type;
                                ThorsAnvil::Serialize::SerializerForBlock<type, Range>         block{parent, printer, range};
                                block.printMembers();
                            }
                        }
                   }
        , sizeFunc{[range = std::move(range)](ThorsAnvil::Serialize::PrinterInterface& printer)
                        {
                            // Never called for strings.
                            using Traits = ThorsAnvil::Serialize::Traits<Range>;
                            return Traits::getPrintSize(printer, range, false);
                        }
                  }
    {
        static_assert(
            ElementCheck<std::ranges::range_value_t<Range>>::value,
            "Range element type rejected by RangeLink's ElementCheck"
        );
    }

    template<ContiguousCharRange R>
    static void write(ThorsAnvil::Serialize::PrinterInterface& printer, R const& range)
    {
        printer.addValue(std::string_view{std::ranges::data(range), static_cast<std::size_t>(std::ranges::size(range))});
    }

    template<CharRange R>
    static void write(ThorsAnvil::Serialize::PrinterInterface& printer, R const& range)
    {
        printer.addStringOpen(0);
        char        buffer[256];
        std::size_t used = 0;
        for (char c: ThorsAnvil::Serialize::RangeMemberExtractor<R>::iterable(range)) {
            buffer[used++] = c;
            if (used == sizeof(buffer)) {
                printer.addStringBlock(std::string_view{buffer, used});
                used = 0;
            }
        }
        if (used != 0) {
            printer.addStringBlock(std::string_view{buffer, used});
        }
        printer.addStringClose();
    }
};

using RangeString = RangeLink<IsStringLike>;

struct RangeLinkSerializer
{
    public:
        template<template<typename> class ElementCheck>
        static std::size_t getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, RangeLink<ElementCheck> const& object)
        {
            return object.sizeFunc(printer);
        }
        template<template<typename> class ElementCheck>
        static void writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, RangeLink<ElementCheck> const& object)
        {
            object.writeFunc(parent, printer);
        }
        template<template<typename> class ElementCheck>
        static void readCustom(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& /*parser*/, RangeLink<ElementCheck>& /*object*/)
        {
            throw std::runtime_error("This class not designed for reading. It is output only.");
            // Note: It could potentially be used for reading.
            //       But I don't have a real use case at this point so want to disable this functionality until
            //       I can understand how it could be used.
        }
};

}

/*
 * ThorsAnvil_MakeTraitCustomSerialize() only generates a full specialization,
 * so the partial specialization for the RangeLink template is written by hand.
 */
namespace ThorsAnvil::Serialize
{
template<template<typename> class ElementCheck>
class Traits<ThorsAnvil::Nisse::MCP::Data::RangeLink<ElementCheck>>
{
    public:
        static constexpr TraitType type = TraitType::Custom_Serialize;
        using SerializingType   = ThorsAnvil::Nisse::MCP::Data::RangeLinkSerializer;
        static std::size_t getPrintSize(PrinterInterface& printer, ThorsAnvil::Nisse::MCP::Data::RangeLink<ElementCheck> const& object, bool)
        {
            return SerializingType::getPrintSize(printer, object);
        }
};
}

#endif
