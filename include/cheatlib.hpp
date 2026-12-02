#pragma once

/*
 * How to use this library:
 * 1. Add this header to your project:
 *        #include "cheatlib.hpp"
 * 2. Compile and link the cpp file together with your code.
 */

#include <cstdint>
#include <cstddef>
#include <vector>
#include <sys/types.h>
#include <string>

namespace CheatLib
{
    pid_t GetProcessID(const char* processName);
    /*
     * Looks for a running process by its name
     * and gives you its process ID (PID).
     * It searches the /proc folder to find the process.
     *
     * Parameters:
     *     processName - The name of the process.
     *
     * Returns:
     *     The PID if the process was found.
     *     0 if the process was not found.
     *
     * Example:
     *
     * int get_pid()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     if (pid == 0)
     *     {
     *         std::cout << "Cannot get PiD" << std::endl;
     *     }
     *     std::cout << pid << std::endl;
     *     return 0;
     * }
     */

    std::string GetProcessName(pid_t pid);
    /*
     * Gets the name of a process when you know its PID.
     *
     * Parameters:
     *     pid - The process ID.
     *
     * Returns:
     *     A std::string with the process name.
     *     What happens if it fails depends on the
     *     implementation (see the cpp file).
     *
     * Example:
     *
     * int get_process_name()
     * {
     *     pid_t pid = 1234;
     *     std::string name = CheatLib::GetProcessName(pid);
     *     std::cout << "Process name of " << pid << " is: " << name << std::endl;
     * }
     */

    uintptr_t GetModuleBaseAddress(const char* moduleName, pid_t pid);
    /*
     * Finds the base address of a loaded module
     * (for example the main program) inside a process.
     *
     * Parameters:
     *     moduleName - The name of the module.
     *                  A part of the name is also OK.
     *     pid        - The ID of the target process.
     *
     * Returns:
     *     The base address if the module was found.
     *     0 if the module was not found.
     *
     * Example:
     *
     * int get_module_base()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t base = CheatLib::GetModuleBaseAddress("main", pid);
     *     if (base == 0)
     *     {
     *         std::cout << "Error by getting the module base address" << std::endl;
     *         return 1;
     *     }
     *     std::cout << "Base address: 0x" << std::hex << base << std::endl;
     *     return 0;
     * }
     */

    uintptr_t GetPointerAddress(pid_t pid, uintptr_t gameBaseAddr, uintptr_t address, const std::vector<uintptr_t>& offsets);
    /*
     * Follows a pointer chain with several levels
     * and gives you the final address.
     *
     * It starts at gameBaseAddr + address.
     * Then it reads a pointer and adds the next offset.
     * It repeats this for every offset in the list.
     *
     * Parameters:
     *     pid          - The ID of the target process.
     *     gameBaseAddr - The base address of the module.
     *     address      - The first offset from the base address.
     *     offsets      - The list of pointer offsets.
     *
     * Returns:
     *     The final address at the end of the chain.
     *     0 if the list is empty or if reading
     *     the memory failed.
     *
     * Example:
     *
     * int get_pointer_address()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t base = CheatLib::GetModuleBaseAddress("main", pid);
     *
     *     std::vector<uintptr_t> offsets = { 0x10, 0x20, 0x30 };
     *     uintptr_t finalAddress = CheatLib::GetPointerAddress(pid, base, 0x1000, offsets);
     *     if (finalAddress == 0)
     *     {
     *         std::cout << "Pointer chain failed" << std::endl;
     *         return 1;
     *     }
     *     std::cout << "Final address: 0x" << std::hex << finalAddress << std::endl;
     *     return 0;
     * }
     */

    bool WriteProcessMemory(pid_t processId, uintptr_t address, const void* buffer, size_t size);
    /*
     * Writes raw data to a memory address
     * in another process.
     *
     * Parameters:
     *     processId - The ID of the target process.
     *     address   - The address where the data goes.
     *     buffer    - A pointer to your local data.
     *     size      - How many bytes to write.
     *
     * Returns:
     *     true  - All bytes were written.
     *     false - The write failed or not all bytes
     *             were written.
     *
     * Example:
     *
     * int write_memory()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t targetAddress = 0x12345678;
     *
     *     int value = 100;
     *     bool success = CheatLib::WriteProcessMemory(pid, targetAddress, &value, sizeof(value));
     *     if (!success)
     *     {
     *         std::cout << "Write failed (permissions?)" << std::endl;
     *         return 1;
     *     }
     *     std::cout << "Wrote " << value << " to the process" << std::endl;
     *     return 0;
     * }
     */

    bool ReadProcessMemory(pid_t processId, uintptr_t address, void* buffer, size_t size);
    /*
     * Reads raw data from a memory address
     * in another process.
     *
     * Parameters:
     *     processId - The ID of the target process.
     *     address   - The address you want to read from.
     *     buffer    - Your local buffer. The data is
     *                 saved here.
     *     size      - How many bytes to read.
     *
     * Returns:
     *     true  - All bytes were read.
     *     false - The read failed or not all bytes
     *             were read.
     *
     * Example:
     *
     * int read_memory()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t targetAddress = 0x12345678;
     *
     *     int value = 0;
     *     bool success = CheatLib::ReadProcessMemory(pid, targetAddress, &value, sizeof(value));
     *     if (!success)
     *     {
     *         std::cout << "Read failed" << std::endl;
     *         return 1;
     *     }
     *     std::cout << "Value in the process: " << value << std::endl;
     *     return 0;
     * }
     */

    void StartFreeze(pid_t pid, uintptr_t address, const void* data, size_t size, int intervalMs);
    /*
     * This is a helper function for FreezeMemory.
     * It starts a background thread that writes
     * the same data to a memory address again
     * and again.
     *
     * Normally you do not need this function.
     * Use FreezeMemory instead.
     *
     * Parameters:
     *     pid        - The ID of the target process.
     *     address    - The memory address to write to.
     *     data       - A pointer to the data you want to write.
     *     size       - How many bytes to write.
     *     intervalMs - The pause between two writes
     *                  (in milliseconds).
     *
     * Returns:
     *     Nothing (void).
     *
     * Example:
     *
     * int start_freeze()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t targetAddress = 0x12345678;
     *
     *     int value = 100;
     *     CheatLib::StartFreeze(pid, targetAddress, &value, sizeof(value), 10);
     *
     *     std::cout << "Freeze is running. Press Enter to stop..." << std::endl;
     *     std::cin.get();
     *
     *     CheatLib::StopFreeze();
     *     return 0;
     * }
     */

    template<typename T>
    void FreezeMemory(pid_t pid, uintptr_t address, T value, int intervalMs = 10)
    {
        CheatLib::StartFreeze(
            pid,
            address,
            &value,
            sizeof(T),
            intervalMs
        );
    }
    /*
     * Keeps writing the same value to a memory
     * address in a background thread.
     * This is useful when a program changes
     * a value all the time and you want to keep
     * it the same.
     *
     * Parameters:
     *     pid        - The ID of the target process.
     *     address    - The memory address to write to.
     *     value      - The value you want to keep writing.
     *     intervalMs - The pause between two writes
     *                  (default: 10 ms).
     *
     * Returns:
     *     Nothing (void).
     *
     * Notes:
     *     - Only one freeze can run at a time.
     *     - If you start a new freeze, the old one stops.
     *     - The value is copied when the freeze starts,
     *       so changing your variable later has no effect.
     *     - You need thread support (compile with -pthread).
     *
     * Example:
     *
     * int freeze_memory()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t targetAddress = 0x12345678;
     *
     *     CheatLib::FreezeMemory<int>(pid, targetAddress, 100);
     *
     *     std::cout << "Value is frozen to 100. Press Enter to stop..." << std::endl;
     *     std::cin.get();
     *
     *     CheatLib::StopFreeze();
     *     return 0;
     * }
     */

    void StopFreeze();
    /*
     * Stops the freeze that is running right now.
     * The function waits until the background
     * thread has really finished.
     *
     * Parameters:
     *     None.
     *
     * Returns:
     *     Nothing (void).
     *
     * Example:
     *
     * int stop_freeze()
     * {
     *     pid_t pid = CheatLib::GetProcessID("main");
     *     uintptr_t targetAddress = 0x12345678;
     *
     *     CheatLib::FreezeMemory<int>(pid, targetAddress, 100);
     *     std::cout << "Freeze started" << std::endl;
     *
     *     std::cin.get();
     *
     *     CheatLib::StopFreeze();
     *     std::cout << "Freeze stopped" << std::endl;
     *     return 0;
     * }
     */

}
