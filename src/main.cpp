#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include <cstdint>
#include <sys/uio.h>
#include <unistd.h>
#include <vector>
#include <dirent.h>
#include <cstdlib>
#include <cstring>
#include <cstddef>
#include <cheatlib/main.hpp>

uintptr_t GetModuleBaseAddress(const char* moduleName, pid_t pid)
{
    uintptr_t baseAddress = 0;

    std::string mapsPath = "/proc/" + std::to_string(pid) + "/maps";
    std::ifstream mapsFile(mapsPath);

    if (!mapsFile.is_open())
        return 0;

    std::string line;

    while (std::getline(mapsFile, line))
    {
        if (line.find(moduleName) != std::string::npos)
        {
            std::stringstream ss(line);
            std::string addressRange;

            ss >> addressRange;

            std::string baseAddressStr = addressRange.substr(
                0, addressRange.find('-')
            );

            baseAddress = std::stoull(baseAddressStr, nullptr, 16);
            break;
        }
    }

    return baseAddress;
}

uintptr_t GetPointerAddress(
    pid_t pid,
    uintptr_t gameBaseAddr,
    uintptr_t address,
    const std::vector<uintptr_t>& offsets)
{
    if (offsets.empty())
        return 0;

    uintptr_t pointerAddress = 0;

    struct iovec local;
    struct iovec remote;

    auto ReadMemory = [&](uintptr_t addr, uintptr_t* buffer) -> bool
    {
        local.iov_base = buffer;
        local.iov_len = sizeof(uintptr_t);

        remote.iov_base = reinterpret_cast<void*>(addr);
        remote.iov_len = sizeof(uintptr_t);

        return process_vm_readv(
            pid,
            &local, 1,
            &remote, 1,
            0
        ) == sizeof(uintptr_t);
    };

    // read initial pointer
    if (!ReadMemory(gameBaseAddr + address, &pointerAddress))
        return 0;

    // resolve pointer chain
    for (size_t i = 0; i < offsets.size() - 1; i++)
    {
        if (!ReadMemory(pointerAddress + offsets[i], &pointerAddress))
            return 0;
    }

    // add last offset
    return pointerAddress + offsets.back();
}

pid_t GetProcessID(const char* processName)
{
    DIR* dir = opendir("/proc");

    if (!dir)
        return 0;

    struct dirent* entry;

    while ((entry = readdir(dir)) != nullptr)
    {
        // only consider numeric directories
        if (entry->d_type != DT_DIR)
            continue;

        char* end;
        pid_t pid = strtol(entry->d_name, &end, 10);

        if (*end != '\0' || pid <= 0)
            continue;

        std::string cmdlinePath =
            "/proc/" + std::to_string(pid) + "/comm";

        std::ifstream file(cmdlinePath);
        std::string name;

        if (file.is_open() && std::getline(file, name))
        {
            if (name == processName)
            {
                closedir(dir);
                return pid;
            }
        }
    }

    closedir(dir);
    return 0;
}

bool WriteProcessMemory(
    pid_t processId,
    uintptr_t address,
    const void* buffer,
    size_t size
) {
    if (!buffer || size == 0)
        return false;

    struct iovec local;
    struct iovec remote;

    local.iov_base = const_cast<void*>(buffer);
    local.iov_len = size;

    remote.iov_base = reinterpret_cast<void*>(address);
    remote.iov_len = size;

    ssize_t written = process_vm_writev(
        processId,
        &local,
        1,
        &remote,
        1,
        0
    );

    return written == static_cast<ssize_t>(size);
}
