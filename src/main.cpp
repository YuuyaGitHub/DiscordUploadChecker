#include <iostream>
#include <filesystem>
#include <string>
#include <windows.h>
#include <iomanip>

namespace fs = std::filesystem;

void EnableAnsiColors() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    if (GetConsoleMode(hOut, &dwMode)) {
        SetConsoleMode(hOut, dwMode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
}

void PrintError(const std::string& msg) {
    std::cout << msg << "\n";
}

std::string ok() {
    return "\x1b[32mYou can upload\x1b[0m"; // This file can be uploaded to Discord
}

std::string ng() {
    return "\x1b[31mYou cannot upload\x1b[0m"; // This file cannot be uploaded to Discord
}

int main(int argc, char* argv[]) {
    EnableAnsiColors();

    if (argc != 2) {
        PrintError("Please specify only one file.");
        return 1;
    }


    std::string path = argv[1];

    try {
        uintmax_t sizeBytes = fs::file_size(path);
        double sizeMB = sizeBytes / (1024.0 * 1024.0);

        std::cout << "File: " << path << "\n";

        std::cout << "Size: " << std::fixed << std::setprecision(1)
                  << sizeMB << " MB\n\n";

        const double LIMIT_FREE  = 10.0;
        const double LIMIT_BASIC = 50.0;
        const double LIMIT_NITRO = 500.0;

        auto check = [&](double limit) {
            return (sizeMB <= limit) ? ok() : ng();
        };

        std::cout << "[Discord Upload Check]\n";
        std::cout << "Free (10MB):        "   << check(LIMIT_FREE)  << "\n";
        std::cout << "Nitro Basic (50MB): "   << check(LIMIT_BASIC) << "\n";
        std::cout << "Nitro (500MB):      "   << check(LIMIT_NITRO) << "\n";

    } catch (const std::exception& e) {
        PrintError("The file could not be read.");
        PrintError(e.what());
    }

    return 0;
}