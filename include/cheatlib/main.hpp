#include <cstdint>
#include <sys/uio.h>
#include <unistd.h>
#include <vector>

#ifndef CHEATLIB_MAIN_H
#define CHEATLIB_MAIN_H

uintptr_t GetModuleBaseAddress(const char* moduleName, pid_t pid);
uintptr_t GetPointerAddress(pid_t pid, uintptr_t gameBaseAddr, uintptr_t address, const std::vector<uintptr_t>& offsets);
pid_t GetProcessID(const char* processName);
bool WriteProcessMemory( pid_t processId, uintptr_t address, const void* buffer, size_t size);

#endif
