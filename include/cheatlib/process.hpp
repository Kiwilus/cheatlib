#pragma once

#include <cstdint>
#include <sys/types.h>

namespace CheatLib
{
    pid_t GetProcessID(const char* processName);

    uintptr_t GetModuleBaseAddress(
        const char* moduleName,
        pid_t pid
    );
}
