#include <fstream>
#include <string>
#include <sstream>
#include <cstdint>
#include <vector>
#include <thread>
#include <atomic>
#include <chrono>
#include <dirent.h>
#include <cstdlib>
#include <sys/uio.h>
#include <unistd.h>

#include <cheatlib.hpp>

namespace CheatLib
{
    /// Section for prozess functions
    pid_t GetProcessID(const char* processName)
    {
        DIR* dir = opendir("/proc");
        if (!dir)
            return 0;

        struct dirent* entry;

        while ((entry = readdir(dir)) != nullptr)
        {
            if (entry->d_type != DT_DIR)
                continue;

            char* end = nullptr;
            pid_t pid = static_cast<pid_t>(strtol(entry->d_name, &end, 10));

            if (end == entry->d_name || *end != '\0' || pid <= 0)
                continue;

            std::string commPath = "/proc/" + std::to_string(pid) + "/comm";
            std::ifstream file(commPath);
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

    std::string GetProcessName(pid_t pid)
    {
        if (pid <= 0)
            return "";

        std::string commPath =
            "/proc/" + std::to_string(pid) + "/comm";

        std::ifstream file(commPath);

        if (!file.is_open())
            return "";

        std::string processName;

        if (std::getline(file, processName))
            return processName;

        return "";
    }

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
            if (line.find(moduleName) == std::string::npos)
                continue;

            std::stringstream ss(line);
            std::string addressRange;
            ss >> addressRange;

            const auto dash = addressRange.find('-');
            if (dash == std::string::npos)
                continue;

            std::string baseAddressStr = addressRange.substr(0, dash);
            baseAddress = static_cast<uintptr_t>(
                std::stoull(baseAddressStr, nullptr, 16)
            );
            break;
        }

        return baseAddress;
    }

    /// Section for memory functions

    uintptr_t GetPointerAddress(
        pid_t pid,
        uintptr_t gameBaseAddr,
        uintptr_t address,
        const std::vector<uintptr_t>& offsets)
    {
        if (offsets.empty())
            return 0;

        uintptr_t pointerAddress = 0;

        auto ReadMemory = [&](uintptr_t addr, uintptr_t* buffer) -> bool
        {
            struct iovec local{};
            struct iovec remote{};

            local.iov_base = buffer;
            local.iov_len = sizeof(uintptr_t);

            remote.iov_base = reinterpret_cast<void*>(addr);
            remote.iov_len = sizeof(uintptr_t);

            return process_vm_readv(
                pid,
                &local, 1,
                &remote, 1,
                0
            ) == static_cast<ssize_t>(sizeof(uintptr_t));
        };

        if (!ReadMemory(gameBaseAddr + address, &pointerAddress))
            return 0;

        for (size_t i = 0; i + 1 < offsets.size(); ++i)
        {
            if (!ReadMemory(pointerAddress + offsets[i], &pointerAddress))
                return 0;
        }

        return pointerAddress + offsets.back();
    }

    bool WriteProcessMemory(
        pid_t processId,
        uintptr_t address,
        const void* buffer,
        size_t size)
    {
        if (!buffer || size == 0)
            return false;

        struct iovec local{};
        struct iovec remote{};

        local.iov_base = const_cast<void*>(buffer);
        local.iov_len = size;

        remote.iov_base = reinterpret_cast<void*>(address);
        remote.iov_len = size;

        const ssize_t written = process_vm_writev(
            processId,
            &local, 1,
            &remote, 1,
            0
        );

        return written == static_cast<ssize_t>(size);
    }

    bool ReadProcessMemory(
        pid_t processId,
        uintptr_t address,
        void* buffer,
        size_t size)
    {
        if (!buffer || size == 0)
            return false;

        struct iovec local{};
        struct iovec remote{};

        local.iov_base = buffer;
        local.iov_len = size;

        remote.iov_base = reinterpret_cast<void*>(address);
        remote.iov_len = size;

        const ssize_t nread = process_vm_readv(
            processId,
            &local, 1,
            &remote, 1,
            0
        );

        return nread == static_cast<ssize_t>(size);
    }

    /// Section for memory freeze functions

    namespace
    {
        std::atomic<bool> freezeRunning{false};
        std::thread freezeThread;
    }

    void StartFreeze(
        pid_t pid,
        uintptr_t address,
        const void* data,
        size_t size,
        int intervalMs)
    {
        if (freezeRunning)
        {
            freezeRunning = false;
            if (freezeThread.joinable())
                freezeThread.join();
        }

        std::vector<unsigned char> buffer(
            static_cast<const unsigned char*>(data),
            static_cast<const unsigned char*>(data) + size
        );

        freezeRunning = true;

        freezeThread = std::thread([pid, address, buffer, intervalMs]()
        {
            while (freezeRunning)
            {
                WriteProcessMemory(
                    pid,
                    address,
                    buffer.data(),
                    buffer.size()
                );
                std::this_thread::sleep_for(
                    std::chrono::milliseconds(intervalMs)
                );
            }
        });
    }

    void StopFreeze()
    {
        freezeRunning = false;
        if (freezeThread.joinable())
            freezeThread.join();
    }
}
