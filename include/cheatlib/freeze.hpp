#pragma once

#include <cstdint>

namespace CheatLib
{
    template<typename T>
    void FreezeMemory(
        pid_t pid,
        uintptr_t address,
        T value,
        int intervalMs = 10
    );

    void StopFreeze();
}
