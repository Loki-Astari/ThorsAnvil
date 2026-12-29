#ifndef THORSANVIL_NISSE_MCP_SERVER_CONFIG_H
#define THORSANVIL_NISSE_MCP_SERVER_CONFIG_H

#include "NisseMCPConfig.h"
#include "DataCommon.h"

#include <string>
#include <string_view>
#include <vector>
#include <utility>
#include <chrono>

namespace ThorsAnvil::Nisse::MCP
{

class ServerConfigBuilder;
class Server;
class ServerConfig
{
    friend class ServerConfigBuilder;
    friend class Server;

    //std::string             name;
    //std::string             version;
    Data::OptResultMetaObject meta;
    std::string               instructions;
    std::vector<Version>      supported;
    long                      ttlMs;
    bool                      promptUpdateNotify;
    bool                      resourceUpdateNotify;
    bool                      toolUpdateNotify;

    public:
        ServerConfig() //std::string_view name, std::string_view version)
            //: name{name}
            //, version{version}
            : instructions{}
            , ttlMs{360000}
            , promptUpdateNotify{true}
            , resourceUpdateNotify{true}
            , toolUpdateNotify{true}
        {}
};

class ServerConfigBuilder
{
    ServerConfig    output;
    void setMeta()  {if (!output.meta.has_value()) {output.meta = Data::ResultMetaObject{};}}
    public:
        ServerConfigBuilder() //std::string_view name, std::string_view version)
            : output{} //name, version}
        {}

        ServerConfigBuilder&& name(std::string_view name)                       && {setMeta();output.meta.value().serverInfo.name = name;return std::move(*this);}
        ServerConfigBuilder&& version(std::string_view version)                 && {setMeta();output.meta.value().serverInfo.version = version;return std::move(*this);}
        ServerConfigBuilder&& title(std::string_view title)                     && {setMeta();output.meta.value().serverInfo.title = title;return std::move(*this);}
        ServerConfigBuilder&& description(std::string_view description)         && {setMeta();output.meta.value().serverInfo.description = description;return std::move(*this);}
        ServerConfigBuilder&& websiteUrl(std::string_view websiteUrl)           && {setMeta();output.meta.value().serverInfo.websiteUrl = websiteUrl;return std::move(*this);}
        // TODO Meta object OptIcons                    icons;


        ServerConfigBuilder&& instructions(std::string_view instructions)       && {output.instructions = instructions;return std::move(*this);}
        ServerConfigBuilder&& addSupportedVersion(Version v)                    && {output.supported.emplace_back(v);return std::move(*this);}
        template<typename Rep, typename Period>
        ServerConfigBuilder&& setTTL(std::chrono::duration<Rep, Period> time)   && {output.ttlMs = std::chrono::duration_cast<std::chrono::milliseconds>(time).count(); return std::move(*this);}
        ServerConfigBuilder&& disablePromptUpdateNotify()                       && {output.promptUpdateNotify=false;return std::move(*this);}
        ServerConfigBuilder&& disableToolUpdateNotify()                         && {output.toolUpdateNotify=false;return std::move(*this);}
        ServerConfigBuilder&& disableResourceUpdateNotify()                     && {output.resourceUpdateNotify=false;return std::move(*this);}

        ServerConfig&& build()                                                  && {return std::move(output);}
};

}

#endif
