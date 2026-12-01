#pragma once

#include <cstdint>
#include <vector>
#include <sys/types.h>

namespace CheatLib
{
    uintptr_t GetPointerAddress(
        pid_t pid,
        uintptr_t gameBaseAddr,
        uintptr_t address,
        const std::vector<uintptr_t>& offsets
    );

    bool WriteProcessMemory(
        pid_t processId,
        uintptr_t address,
        const void* buffer,
        size_t size
    );
}
