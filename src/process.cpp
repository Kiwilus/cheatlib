#include <fstream>
#include <string>
#include <sstream>
#include <cstdint>
#include <sys/uio.h>
#include <unistd.h>
#include <dirent.h>
#include <cstdlib>
#include <cheatlib/process.hpp>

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
