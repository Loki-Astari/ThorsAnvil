#ifndef THORSANVIL_NISSE_MCP_NISSE_CLIENT_THOR_GET_H
#define THORSANVIL_NISSE_MCP_NISSE_CLIENT_THOR_GET_H

#include "NisseClientConfig.h"

#include "NisseHTTP/URL.h"
#include "NisseHTTP/Util.h"
#include "NisseHTTP/HeaderRequest.h"
#include "NisseHTTP/StreamInput.h"
#include "NisseHTTP/StreamOutput.h"
#include "ThorsSocket/SocketStream.h"

#include <iostream>

namespace ThorsAnvil::Nisse::Client
{

using HTTP::URL;
using HTTP::Method;
using HTTP::BodyEncoding;
using HTTP::HeaderRequest;
using HTTP::StreamInput;
using HTTP::StreamBufInput;
using HTTP::StreamOutput;
using HTTP::StreamBufOutput;
using HTTP::Encoding;
using HTTP::Version;

class ThorGet
{
    static ThorsAnvil::ThorsSocket::SocketInit  getInit(URL const& url);

    void sendHeaderIfNotSent(BodyEncoding bodyEncoding);
    void readFirstLine();
    void readHeaders();

    ThorsAnvil::ThorsSocket::SocketStream       socket;
    StreamOutput                                output;
    StreamInput                                 input;
    bool                                        sent;
    HeaderRequest                               headers;
    Version                                     version;
    int                                         status;
    std::string                                 message;

    public:
        ThorGet(URL const& url):                ThorGet(Version::HTTP1_1, Method::GET, url) {}
        ThorGet(Method method, URL const& url): ThorGet(Version::HTTP1_1, method, url)      {}
        ThorGet(Version v, Method method, URL const& url);

        ThorGet& addHeader(std::string_view header, std::string_view value);

        Version                 getVersion()        const {return version;}
        int                     getStatus()         const {return status;}
        std::string const&      getStatusMessage()  const {return message;}
        HeaderRequest const&    getHeaders()        const {return headers;}


        std::ostream& data(BodyEncoding encoding);  // When sending data to the destination.
        std::istream& body();                       // To read the response.
};

}

#if defined(NISSEMCP_HEADER_ONLY) && NISSEMCP_HEADER_ONLY == 1
#include "ThorGet.source"
#endif

#endif
