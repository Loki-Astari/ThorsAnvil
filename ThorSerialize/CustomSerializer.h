#ifndef THORSANVIL_SERIALIZE_CUSTOM_SERIALIZER_H
#define THORSANVIL_SERIALIZE_CUSTOM_SERIALIZER_H

#include "Serialize.h"

namespace ThorsAnvil::Serialize
{

/*
 * This class is designed to be used with ThorsAnvil_MakeTraitCustomSerialize()
 *
 * It is Serialization class for std::variant<X, Y, Z, ...>
 *
 * Note: The standard Traits for std::variant<> will work automatically when
 *       X/Y/Z are all classes with a common field that can be used to identify the type
 *       in the JSON.
 *
 * This class is used when the members X/Y/Z do not have a common field like in situations
 * where X/Y/Z are POD value types.
 *
 * You will need to implement the method readCustom(parent, parser, object) to read the JSON
 * and create the correct value to put in the 'object' parameter.
 */
template<typename Input, typename Output = Input>
class SerializeVariant
{
    struct IdWriter
    {
        ThorsAnvil::Serialize::Serializer&          parent;
        ThorsAnvil::Serialize::PrinterInterface&    printer;
        template<typename T>
        void operator()(T const& val) const
        {
            using Base = std::remove_cvref_t<T>;
            using Traits = ThorsAnvil::Serialize::Traits<Base>;
            Base const& val1 =  std::any_cast<Base>(val);
            ThorsAnvil::Serialize::SerializerForBlock<Traits::type, Base> serializer(parent, printer, val1);
            serializer.printMembers();
        }
    };
    struct IdSizer
    {
        ThorsAnvil::Serialize::PrinterInterface&    printer;
        template<typename T>
        std::size_t operator()(T const& val) const
        {
            using Base = std::remove_cvref_t<T>;
            using Traits = ThorsAnvil::Serialize::Traits<Base>;
            return Traits::getPrintSize(printer, val, true);
        }
    };
    protected:
    template<typename T, ThorsAnvil::Serialize::TraitType Type = ThorsAnvil::Serialize::TraitType::Map>
    static void readCustomObject(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, Input& object)
    {
        ThorsAnvil::Serialize::DeSerializationForBlock<Type, T>     block{parent, parser};

        object.template emplace<T>(T{});
        block.scanObject(std::get<T>(object));
    }
    template<typename T>
    static void readCustomValue(ThorsAnvil::Serialize::DeSerializer& /*parent*/, ThorsAnvil::Serialize::ParserInterface& parser, Input& object)
    {
        T value;
        parser.getValue(value);
        object = value;
    }
    public:
        static std::size_t getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, Input const& object)
        {
            return std::visit(IdSizer{printer}, static_cast<Output const&>(object));
        }
        static void writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, Input const& object)
        {
            std::visit(IdWriter{parent, printer}, static_cast<Output const&>(object));
        }
        // You need to implement this function:
        // static void readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, Input& object);
        //     Use the parser to look at the next thing the parser can see an use it to build object.
        //     Example See: https://github.com/Loki-Astari/NisseMCP/blob/master/src/NisseMCP/PODValue.h   => PODValueSerializer
        //     Note: We use the static_cast to convert to the 'Output' type we need.
        //           Normally this is the same as the 'Input' type but it could be different.
};

/*
 * This class is designed to be used with ThorsAnvil_MakeTraitCustomSerialize()
 *
 * It is used when the 'Input' type is not the one you want serialized/desrialized but it can be easily cast to a reference
 * of the type you want to be serialized/deserialized.
 *      Example: https://github.com/Loki-Astari/NisseMCP/blob/master/src/NisseMCP/MapPODValue.h
 *
 * The class 'Input' must be castable to 'Output' type.
 *      The simplest way is to implement the `operator Output&() {return <the Output type>;}`
 *      But there are other ways (like private base class where the SerializeSimpleCast is a friend of Input.
 */
template<typename Input, typename Output>
class SerializeSimpleCast
{
    using Traits = ThorsAnvil::Serialize::Traits<Output>;
    static auto constexpr type = Traits::type;

    public:
        static std::size_t  getPrintSize(ThorsAnvil::Serialize::PrinterInterface& printer, Input const& object)
        {
            return Traits::getPrintSize(printer, static_cast<Output const&>(object), false);
        }
        static void         writeCustom(ThorsAnvil::Serialize::Serializer& parent, ThorsAnvil::Serialize::PrinterInterface& printer, Input const& object)
        {
            ThorsAnvil::Serialize::SerializerForBlock<type, Output>         block{parent, printer, static_cast<Output const&>(object)};
            block.printMembers();
        }
        static void         readCustom(ThorsAnvil::Serialize::DeSerializer& parent, ThorsAnvil::Serialize::ParserInterface& parser, Input& object)
        {
            ThorsAnvil::Serialize::DeSerializationForBlock<type, Output>    block{parent, parser};
            block.scanObject(static_cast<Output&>(object));
        }
};

}

#endif
