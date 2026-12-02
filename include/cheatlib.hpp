#pragma once

#include <cstdint>
#include <vector>
#include <sys/types.h>

namespace CheatLib
{
    pid_t GetProcessID(const char* processName);

    uintptr_t GetModuleBaseAddress(
        const char* moduleName,
        pid_t pid
    );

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

    bool ReadProcessMemory(
        pid_t processId,
        uintptr_t address,
        void* buffer,
        size_t size
    );

    void StartFreeze(
    pid_t pid,
        uintptr_t address,
        const void* data,
        size_t size,
        int intervalMs
    );

    template<typename T>
    void FreezeMemory(
        pid_t pid,
        uintptr_t address,
        T value,
        int intervalMs = 10
    )
    {
        CheatLib::StartFreeze(pid, address, &value, sizeof(T), intervalMs);
    }

    void StopFreeze();
}
