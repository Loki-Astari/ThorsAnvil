#ifndef THORSANVIL_NISSE_MCP_CLIENT_INTERFACE_H
#define THORSANVIL_NISSE_MCP_CLIENT_INTERFACE_H

#include "NisseMCPConfig.h"
#include "DataPrompt.h"
#include "DataTool.h"
#include "DataResource.h"

#include <string>
#include <vector>
#include <chrono>
#include <utility>

namespace ThorsAnvil::Nisse::MCP::ClientType
{

// Information retrieved from the Server.
struct ServerInfo
{
    using DurationMilliSecs = std::chrono::milliseconds;

    Data::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 version;
    std::string                 description;
    std::string                 websiteUrl;
    std::string                 instructions;
    bool                        prompts;
    bool                        tools;
    bool                        resources;
    DurationMilliSecs           ttl;
};

// The prompt object info returned from the server.
struct Prompt
{
    std::string                 name;
    std::string                 title;
    std::string                 description;
    Data::Icons                 icons;
    Data::PromptArguments       arguments;

    Prompt(Data::Prompt&& from)
        : name{std::move(from.name)}
    {
        if (from.title.has_value()) {
            title   = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.arguments.has_value()) {
            arguments = std::move(from.arguments.value());
        }
    }
};
using Prompts = std::vector<Prompt>;

// The tool object returned from the server.
struct Tool
{
    Data::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 description;
    Data::InputSchema           inputSchema;
    Data::OptOutputSchema       outputSchema;
    Data::OptToolAnnotations    annotations;

    Tool(Data::Tool&& from)
        : name{std::move(from.name)}
        , inputSchema{std::move(from.inputSchema)}
    {
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.title.has_value()) {
            title = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.outputSchema.has_value()) {
            outputSchema = std::move(from.outputSchema.value());
        }
        if (from.annotations.has_value()) {
            annotations = std::move(from.annotations.value());
        }
    }
};
using Tools = std::vector<Tool>;

// The resource object returned from the server;
struct Resource
{
    Data::Icons                 icons;
    std::string                 name;
    std::string                 title;
    std::string                 uri;
    std::string                 description;
    std::string                 mimeType;
    Data::Annotations           annotations;
    long                        size;

    Resource(Data::Resource&& from)
        : name{std::move(from.name)}
    {
        if (from.uri.has_value()) {
            uri = std::move(from.uri.value());
        }
        else if (from.uriTemplate.has_value()) {
            uri = std::move(from.uriTemplate.value());
        }
        if (from.icons.has_value()) {
            icons = std::move(from.icons.value());
        }
        if (from.title.has_value()) {
            title = std::move(from.title.value());
        }
        if (from.description.has_value()) {
            description = std::move(from.description.value());
        }
        if (from.mimeType.has_value()) {
            mimeType = std::move(from.mimeType.value());
        }
        if (from.annotations.has_value()) {
            annotations = std::move(from.annotations.value());
        }
        if (from.size.has_value()) {
            size = std::move(from.size.value());
        }
    }
};
using Resources = std::vector<Resource>;

}

#endif
