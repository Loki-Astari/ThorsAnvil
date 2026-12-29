#ifndef THORSANVIL_NISSE_MCP_JSON_RPC_H
#define THORSANVIL_NISSE_MCP_JSON_RPC_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"
#include "SerializableId.h"

#include "ThorSerialize/Traits.h"

#include <string>
#include <string_view>
#include <optional>
#include <utility>
#include <type_traits>

namespace ThorsAnvil::Nisse::MCP
{
    struct LogInfoInternal;
}

namespace ThorsAnvil::Nisse::MCP
{

using Generic       = ThorsAnvil::Serialize::AnyBlock;
using JsonId        = Data::RequestId;
using OptJsonId     = std::optional<JsonId>;

struct LogInfoRead;

// Used for outgoing requests.
template<typename Param>
struct JsonRPCRequest
{
    std::string_view                    jsonrpc;
    OptJsonId                           id;         // id can be number / null
                                                    // Note: A notification can be sent either way and does not have an id.
                                                    //       As a result there is no response for a notification.
    CRef<std::string>                   method;
    CRef<Param>                         params;

    public:
        JsonRPCRequest(JsonId id, std::string const& method, Param const& params)
            : jsonrpc{"2.0"}
            , id{std::move(id)}
            , method{method}
            , params{params}
        {}
        JsonRPCRequest(std::string const& method, Param const& params)
            : jsonrpc{"2.0"}
            , id{}
            , method{method}
            , params{params}
        {}
};

// Used for outgoing response
template<typename Param>
struct JsonRPCResponse
{
    std::string                         jsonrpc;
    SerializableId                      id;         // id can be number / string (response must have an id no null value allowed).
    Ref<Param>                          result;
    public:
        JsonRPCResponse(SerializableId id, Param& result)
            : jsonrpc{"2.0"}
            , id{std::move(id)}
            , result{result}
        {}
};

// Used for incoming messages.
// These may be request/notifications/response
struct JsonRPCInput
{
    std::string                         jsonrpc;
    OptSerializableId                   id;         // id can be number / string / null  (not support incoming Id's with String).
                                                    // Note: A notification can be sent either way and does not have an id.
                                                    //       As a result there is no response for a notification.
    OptString                           method;
    std::optional<Generic>              params;
    std::optional<Generic>              result;
    std::optional<Generic>              error;
};

// Primary template: fallback to Default
template <typename T, typename = void>
struct GetReturnTypeIfExists
{
    using type = T;
};

// Partial specialization: active only when T::my_type is valid
template <typename T>
struct GetReturnTypeIfExists<T, std::void_t<typename T::ReturnType>>
{
    using type = typename T::ReturnType;
};

template<typename T>
using GetReturnTypeIfExists_t = typename GetReturnTypeIfExists<T>::type;

struct NoData {};
struct ErrorMsg
{
    std::string                         message;
};

template<typename ErrorData = LogInfoInternal>
struct ErrorOut
{
    using ErrorReturnType       = GetReturnTypeIfExists_t<ErrorData>;
    using ErrorReturnTypeCRef   = CRef<ErrorReturnType>;
    using ErrorDataCRef         = CRef<ErrorData>;

    int                                 code;
    // TODO: Make this a string_view for outgoing. string for incoming.
    std::string                         message;
    ErrorData                           logData;
    ErrorReturnTypeCRef                 data;

    public:
        ErrorOut(int code, std::string_view message, ErrorData&& data)
            : code{code}
            , message{message}
            , logData{std::move(data)}
            , data{logData}
        {}
};
template<typename ErrorData>
using ErrorOutCRef = CRef<ErrorOut<ErrorData>>;

template<typename ErrorData = LogInfoInternal>
struct JsonRPCErrorOut
{
    std::string                         jsonrpc;
    OptSerializableId                   id;
    ErrorOutCRef<ErrorData>             error;
    public:
        JsonRPCErrorOut(OptSerializableId const& id, ErrorOut<ErrorData> const& error)
            : jsonrpc("2.0")
            , id{id}
            , error{error}
        {}
};

using namespace std::string_view_literals;

template<typename ErrorData = LogInfoInternal>
struct MCPParseError: public ErrorOut<ErrorData>
{
    public:
        MCPParseError(ErrorData&& data)
            : ErrorOut<ErrorData>{-32700, "Parser Error"sv, std::move(data)}
        {}
};

template<typename ErrorData = LogInfoInternal>
struct MCPInvalidRequest: public ErrorOut<ErrorData>
{
    public:
        MCPInvalidRequest(ErrorData&& data)
            : ErrorOut<ErrorData>{-32600, "Invalid Request"sv, std::move(data)}
        {}
};

template<typename ErrorData = LogInfoInternal>
struct MCPMethodNotFound: public ErrorOut<ErrorData>
{
    public:
        MCPMethodNotFound(ErrorData&& data)
            : ErrorOut<ErrorData>{-32601, "Method not found"sv, std::move(data)}
        {}
};

template<typename ErrorData = LogInfoInternal>
struct MCPInvalidParam: public ErrorOut<ErrorData>
{
    public:
        MCPInvalidParam(ErrorData&& data)
            : ErrorOut<ErrorData>{-32602, "Invalid params"sv, std::move(data)}
        {}
        MCPInvalidParam(std::string_view errorMsg, ErrorData&& data)
            : ErrorOut<ErrorData>{-32602, errorMsg, std::move(data)}
        {}
};

template<typename ErrorData = LogInfoInternal>
struct MCPInternalError: public ErrorOut<ErrorData>
{
    public:
        MCPInternalError(ErrorData&& data)
            : ErrorOut<ErrorData>{-32603, "Internal error"sv, std::move(data)}
        {}
};


template<typename ErrorData = LogInfoRead>
struct ErrorIn
{
    int                                 code;
    std::string                         message;
    std::optional<ErrorData>            data;
};

template<typename ErrorData = LogInfoRead>
struct JsonRPCErrorIn
{
    std::string                         jsonrpc;
    OptSerializableId                   id;
    ErrorIn<ErrorData>                  error;
};


}

ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCRequest,    jsonrpc, id, method, params);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::JsonRPCInput,                  jsonrpc, id, method, params, result, error);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCResponse,   jsonrpc, id, result);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::NoData);
ThorsAnvil_MakeTrait(ThorsAnvil::Nisse::MCP::ErrorMsg,                      message);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::ErrorOut,          code, message, data);
ThorsAnvil_Template_ExpandTemplate(1, 1, ThorsAnvil::Nisse::MCP::ErrorOut, ThorsAnvil::Nisse::MCP::MCPParseError);
ThorsAnvil_Template_ExpandTemplate(1, 1, ThorsAnvil::Nisse::MCP::ErrorOut, ThorsAnvil::Nisse::MCP::MCPInvalidRequest);
ThorsAnvil_Template_ExpandTemplate(1, 1, ThorsAnvil::Nisse::MCP::ErrorOut, ThorsAnvil::Nisse::MCP::MCPMethodNotFound);
ThorsAnvil_Template_ExpandTemplate(1, 1, ThorsAnvil::Nisse::MCP::ErrorOut, ThorsAnvil::Nisse::MCP::MCPInvalidParam);
ThorsAnvil_Template_ExpandTemplate(1, 1, ThorsAnvil::Nisse::MCP::ErrorOut, ThorsAnvil::Nisse::MCP::MCPInternalError);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCErrorOut,   jsonrpc, id, error);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::ErrorIn,           code, message, data);
ThorsAnvil_Template_MakeTrait(1, ThorsAnvil::Nisse::MCP::JsonRPCErrorIn,    jsonrpc, id, error);

#endif
