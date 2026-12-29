#ifndef THORSANVIL_NISSE_MCP_ACTION_H
#define THORSANVIL_NISSE_MCP_ACTION_H

#define  ACTION_METHOD(Key)                         \
    static std::string const& method()              \
    {                                               \
        static std::string const methodVal  = #Key; \
        return methodVal;                           \
    }

#endif
