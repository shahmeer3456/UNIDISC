# 🔧 Compiler Installation & Build Guide

## Option 1: Install MinGW-w64 (Recommended)

### Step 1: Download MinGW-w64
1. Visit: https://www.mingw-w64.org/downloads/
2. OR direct download: https://github.com/niXman/mingw-builds-binaries/releases
3. Download: `x86_64-13.2.0-release-posix-seh-ucrt-rt_v11-rev1.7z`

### Step 2: Extract
1. Extract to `C:\mingw64`
2. Ensure path is: `C:\mingw64\bin\g++.exe`

### Step 3: Add to PATH
```powershell
# Open PowerShell as Administrator
$env:Path += ";C:\mingw64\bin"
[Environment]::SetEnvironmentVariable("Path", $env:Path, [EnvironmentVariableTarget]::Machine)

# Verify installation
g++ --version
```

### Step 4: Build Project
```powershell
cd "c:\Users\hussa\Desktop\discrete project"
.\build.ps1
```

---

## Option 2: Visual Studio Build

### Prerequisites
- Visual Studio 2019 or later
- C++ Desktop Development workload

### Build Steps

#### Method A: Command Line (Developer Command Prompt)
```cmd
cd "c:\Users\hussa\Desktop\discrete project"

cl /EHsc /std:c++17 /I include ^
   src\Student.cpp ^
   src\Course.cpp ^
   src\Faculty.cpp ^
   src\Room.cpp ^
   src\CourseScheduler.cpp ^
   src\StudentGroupManager.cpp ^
   src\InductionVerifier.cpp ^
   src\LogicEngine.cpp ^
   src\SetOperations.cpp ^
   src\RelationsModule.cpp ^
   src\FunctionsModule.cpp ^
   src\ConsistencyChecker.cpp ^
   src\UniversitySystem.cpp ^
   Main.cpp ^
   /Fe:build\unidisc_engine.exe

build\unidisc_engine.exe
```

#### Method B: Create Visual Studio Solution
1. Open Visual Studio
2. Create new project: "Empty Project"
3. Add existing items:
   - All `.h` files from `include/`
   - All `.cpp` files from `src/`
   - `Main.cpp`
4. Project Properties:
   - C++ → Language → C++ Language Standard: C++17
   - C++ → General → Additional Include Directories: `include`
5. Build → Build Solution (F7)
6. Run (F5)

---

## Option 3: MSYS2 (Alternative)

### Install MSYS2
```powershell
# Download from: https://www.msys2.org/
# Install to default location

# Open MSYS2 terminal
pacman -Syu
pacman -S mingw-w64-x86_64-gcc

# Add to PATH
$env:Path += ";C:\msys64\mingw64\bin"
```

### Build
```bash
cd "/c/Users/hussa/Desktop/discrete project"
g++ -std=c++17 -Iinclude src/*.cpp Main.cpp -o build/unidisc_engine.exe
```

---

## Option 4: Online Compiler (Quick Test)

### For Quick Testing
1. Visit: https://www.onlinegdb.com/online_c++_compiler
2. Paste all code files
3. Combine into single file (not recommended for large projects)

**Note:** Not suitable for full project demonstration

---

## Build Script Explanation

### What build.ps1 Does
```powershell
# 1. Creates build directory
New-Item -ItemType Directory -Path "build" -Force

# 2. Compiles all source files
g++ -std=c++17 -Iinclude src/*.cpp Main.cpp -o build/unidisc_engine.exe

# 3. Reports success/failure
```

### Manual Build Command
```powershell
# Single line compilation
g++ -std=c++17 -Iinclude -Wall -Wextra src/Student.cpp src/Course.cpp src/Faculty.cpp src/Room.cpp src/CourseScheduler.cpp src/StudentGroupManager.cpp src/InductionVerifier.cpp src/LogicEngine.cpp src/SetOperations.cpp src/RelationsModule.cpp src/FunctionsModule.cpp src/ConsistencyChecker.cpp src/UniversitySystem.cpp Main.cpp -o build/unidisc_engine.exe
```

### Flags Explained
- `-std=c++17` : Use C++17 standard
- `-Iinclude` : Add include directory
- `-Wall` : Enable all warnings
- `-Wextra` : Enable extra warnings
- `-o` : Output file name

---

## Troubleshooting

### Error: "g++ is not recognized"
**Solution:** Install MinGW-w64 and add to PATH

### Error: "Cannot find include files"
**Solution:** Ensure you're in project root directory with `include/` folder

### Error: "Linking errors"
**Solution:** Ensure all .cpp files are included in build command

### Error: "Permission denied"
**Solution:** Run PowerShell/Command Prompt as Administrator

### Warning: "Deprecated features"
**Solution:** These are informational, code will still compile

---

## Building Tests

### Unit Tests Compilation
```powershell
g++ -std=c++17 -Iinclude src/*.cpp tests/unit_tests.cpp -o build/unit_tests.exe
```

### Run Tests
```powershell
.\build\unit_tests.exe
```

---

## Alternative: CMake Build (Advanced)

### Create CMakeLists.txt
```cmake
cmake_minimum_required(VERSION 3.15)
project(UnidiscEngine)

set(CMAKE_CXX_STANDARD 17)

include_directories(include)

file(GLOB SOURCES "src/*.cpp")
add_executable(unidisc_engine ${SOURCES} Main.cpp)
```

### Build with CMake
```powershell
mkdir cmake-build
cd cmake-build
cmake ..
cmake --build .
```

---

## Verification

### After Successful Build
```powershell
# Check executable exists
Test-Path "build\unidisc_engine.exe"

# Check file size (should be > 100KB)
(Get-Item "build\unidisc_engine.exe").Length

# Run the program
.\build\unidisc_engine.exe
```

### Expected Output
```
    ╔═══════════════════════════════════════════════════════════════════════════╗
    ║                          UNIDISC ENGINE                                   ║
    ║                  FAST University Management System                        ║
    ╚═══════════════════════════════════════════════════════════════════════════╝

 Initializing UNIDISC ENGINE...
 ✓ System initialized successfully!
```

---

## Build Optimization

### Debug Build (for development)
```powershell
g++ -std=c++17 -Iinclude -g -O0 src/*.cpp Main.cpp -o build/debug.exe
```

### Release Build (for submission)
```powershell
g++ -std=c++17 -Iinclude -O3 -DNDEBUG src/*.cpp Main.cpp -o build/unidisc_engine.exe
```

### Flags:
- `-g` : Include debugging symbols
- `-O0` : No optimization (faster compilation)
- `-O3` : Maximum optimization
- `-DNDEBUG` : Disable assertions

---

## Continuous Build

### Watch and Auto-Build (PowerShell)
```powershell
while ($true) {
    Clear-Host
    Write-Host "Building..." -ForegroundColor Cyan
    .\build.ps1
    Write-Host "`nWaiting for changes... (Ctrl+C to stop)" -ForegroundColor Yellow
    Start-Sleep -Seconds 5
}
```

---

## Platform-Specific Notes

### Windows 11/10
- Use PowerShell 7+ for best experience
- Windows Terminal recommended
- Enable UTF-8 support in console

### Windows with WSL (Windows Subsystem for Linux)
```bash
# Install g++ in WSL
sudo apt update
sudo apt install g++

# Build
g++ -std=c++17 -Iinclude src/*.cpp Main.cpp -o build/unidisc_engine

# Run
./build/unidisc_engine
```

---

## IDE Setup

### Visual Studio Code
1. Install C/C++ extension
2. Install Code Runner extension
3. Create `.vscode/tasks.json`:
```json
{
    "version": "2.0.0",
    "tasks": [
        {
            "label": "Build UNIDISC",
            "type": "shell",
            "command": "g++",
            "args": [
                "-std=c++17",
                "-Iinclude",
                "src/*.cpp",
                "Main.cpp",
                "-o",
                "build/unidisc_engine.exe"
            ],
            "group": {
                "kind": "build",
                "isDefault": true
            }
        }
    ]
}
```
4. Press `Ctrl+Shift+B` to build

### CLion
1. Open project folder
2. CLion auto-detects C++ files
3. Click "Build" → "Build Project"
4. Run configuration auto-created

---

## Quick Build Check

### Verify Your Setup
```powershell
# Run this PowerShell script
Write-Host "Checking build environment..." -ForegroundColor Cyan

# 1. Check g++
if (Get-Command g++ -ErrorAction SilentlyContinue) {
    Write-Host "✓ g++ found: $(g++ --version | Select-Object -First 1)" -ForegroundColor Green
} else {
    Write-Host "✗ g++ not found" -ForegroundColor Red
}

# 2. Check project structure
if (Test-Path "include") {
    Write-Host "✓ include/ directory found" -ForegroundColor Green
} else {
    Write-Host "✗ include/ directory missing" -ForegroundColor Red
}

if (Test-Path "src") {
    Write-Host "✓ src/ directory found" -ForegroundColor Green
} else {
    Write-Host "✗ src/ directory missing" -ForegroundColor Red
}

# 3. Check source files
$sourceCount = (Get-ChildItem "src" -Filter "*.cpp").Count
Write-Host "✓ Found $sourceCount source files" -ForegroundColor Green

# 4. Try build
Write-Host "`nAttempting build..." -ForegroundColor Yellow
.\build.ps1
```

---

## Final Checklist

Before running the program:
- [ ] Compiler installed (g++ or MSVC)
- [ ] PATH variable configured
- [ ] Project directory structure intact
- [ ] All source files present
- [ ] Build script executable
- [ ] build/ directory exists
- [ ] No compilation errors

**Once all checks pass, you're ready to run UNIDISC ENGINE!** 🚀

---

## Support Resources

- MinGW-w64: https://www.mingw-w64.org/
- Visual Studio: https://visualstudio.microsoft.com/
- MSYS2: https://www.msys2.org/
- C++ Documentation: https://en.cppreference.com/

---

**Remember:** The first build might take 10-30 seconds. Subsequent builds will be faster!
