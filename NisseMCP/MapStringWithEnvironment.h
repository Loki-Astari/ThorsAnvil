#ifndef THORSANVIL_NISSE_MCP_MAP_STRING_WITH_ENVIRONMENT_H
#define THORSANVIL_NISSE_MCP_MAP_STRING_WITH_ENVIRONMENT_H

#include "NisseMCPConfig.h"
#include "Common.h"

#include <string>
#include <string_view>

#include <stdio.h>

// From stdio.h
extern char** environ;

namespace ThorsAnvil::Nisse::MCP
{
    class MapStringWithEnvironment: public MapString
    {
        public:
            MapStringWithEnvironment()
            {
                // Pull the local environment into the "Values" map.
                for (char** loop = environ; (*loop); ++loop) {
                    std::string_view variableAndValue{*loop};

                    auto find = variableAndValue.find('=');
                    std::string_view variable = variableAndValue.substr(0, find);
                    std::string_view value    = find == std::string_view::npos ? ""sv : variableAndValue.substr(find + 1);

                    insert_or_assign(std::string{variable}, std::string{value});
                    // Note: This will overridden by:
                    //      1: "Session" info.
                    //      2: RFC-6570 variables.
                    //      3: Query Parameters.

                }
                // TODO: Add session info to values.
            }
    };
}

#endif
