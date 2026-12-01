#include <cstdint>
#include <sys/uio.h>
#include <unistd.h>
#include <dirent.h>
#include <thread>
#include <atomic>
#include <chrono>
#include <cheatlib/freeze.hpp>

std::atomic<bool> freezeRunning{false};
std::thread freezeThread;

template<typename T>
void FreezeMemory(pid_t pid, uintptr_t address, T value, int intervalMs = 10)
{
    if (freezeRunning)
    {
        freezeRunning = false;
        if (freezeThread.joinable())
            freezeThread.join();
    }

    freezeRunning = true;

    freezeThread = std::thread([pid, address, value, intervalMs]()
    {
        while (freezeRunning)
        {
            WriteProcessMemory(pid, address, &value, sizeof(T));
            std::this_thread::sleep_for(std::chrono::milliseconds(intervalMs));
        }
    });
}

void StopFreeze()
{
    freezeRunning = false;
    if (freezeThread.joinable())
        freezeThread.join();
}
