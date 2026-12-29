#ifndef THORSANVIL_NISSE_MCP_CLIENT_CONFIG_H
#define THORSANVIL_NISSE_MCP_CLIENT_CONFIG_H

#include "NisseMCPConfig.h"
#include "Common.h"

#include <string>
#include <string_view>
#include <algorithm>
#include <iterator>
#include <utility>

namespace ThorsAnvil::Nisse::MCP
{

class Client;
class ClientConfigBuilder;
class ClientConfig
{
    friend class Client;
    friend class ClientConfigBuilder;
    std::string         appPath;
    Strings             appArgs;
    std::string         host;
    int                 port;
    std::string         token;

    Versions            supportedVersions;
    bool                autoUpdateExpiredCache  = true;

    ClientConfig(std::string_view app, ListStringView args)
        : appPath{app}
        , appArgs{std::begin(args), std::end(args)}
    {}
    ClientConfig(std::string_view host, int port, std::string_view token)
        : host{host}
        , port{port}
        , token{token}
    {}
};
class ClientConfigBuilder
{
    ClientConfig  output;
    public:
        ClientConfigBuilder(std::string_view app, ListStringView args)
            : output(app, args)
        {}
        ClientConfigBuilder(std::string_view host, int port, std::string_view token)
            : output{host, port, token}
        {}

        ClientConfigBuilder&& appendArgs(ListString args)       && {std::copy(std::begin(args), std::end(args), std::back_inserter(output.appArgs));return std::move(*this);}
        ClientConfigBuilder&& addVersion(Version versions)      && {output.supportedVersions.emplace_back(versions);   return std::move(*this);}
        ClientConfigBuilder&& addVersion(ListVersion versions)  && {std::copy(std::begin(versions), std::end(versions), std::back_inserter(output.supportedVersions));  return std::move(*this);}
        ClientConfigBuilder&& disableAutoUpdate()               && {output.autoUpdateExpiredCache = false;return std::move(*this);}
        ClientConfig&& build()                                  && {return std::move(output);}
};

}

#endif
