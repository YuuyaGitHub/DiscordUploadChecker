# DiscordUploadChecker
A simple command-line tool that checks whether a specified file can be uploaded to Discord based on the upload limits (Free, Nitro Basic, Nitro).

# Usage
Simply specify the file you want to check after the program.
```cmd
DiscordUploadChecker.exe <file_path>
```

# Build
## Visual Studio Developer Command Prompt
```bash
cl /std:c++17 /EHsc main.cpp /FeDiscordUploadChecker.exe
```

## MinGW g++
```bash
g++ main.cpp -std=c++17 -O2 -o DiscordUploadChecker.exe
```

# Disclaimer
This tool merely checks file sizes and compares them against Discord’s upload limits. It does not affect Discord’s behavior, settings, or account in any way.<br>
The developer assumes no responsibility for any issues, losses, or damages resulting from its use.
