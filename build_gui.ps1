# Build script for UNIDISC ENGINE GUI
# Compile all source files and create GUI executable with resources

Write-Host "Building UNIDISC ENGINE GUI..." -ForegroundColor Cyan

# Create build directory
if (-not (Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

# Compiler settings
$compiler = "g++"
$windres = "windres"
$cppStd = "-std=c++17"
$includeDir = "-Iinclude"
$warnings = "-Wall -Wextra"
$output = "-o build/unidisc_gui.exe"
$libs = "-lgdi32 -lcomctl32 -lcomdlg32"

# Source files
$sources = @(
    "src/Student.cpp",
    "src/Course.cpp",
    "src/Faculty.cpp",
    "src/Room.cpp",
    "src/CourseScheduler.cpp",
    "src/StudentGroupManager.cpp",
    "src/InductionVerifier.cpp",
    "src/LogicEngine.cpp",
    "src/SetOperations.cpp",
    "src/RelationsModule.cpp",
    "src/FunctionsModule.cpp",
    "src/ConsistencyChecker.cpp",
    "src/FileHandler.cpp",
    "src/UniversitySystem.cpp",
    "MainGUI.cpp"
)

# Compile resource file
Write-Host "Compiling resources..." -ForegroundColor Yellow
$resCmd = "$windres resources.rc -O coff -o build/resources.o"
Write-Host $resCmd -ForegroundColor Gray

try {
    Invoke-Expression $resCmd
    
    if ($LASTEXITCODE -ne 0) {
        Write-Host "`n[ERROR] Resource compilation failed" -ForegroundColor Red
        exit 1
    }
} catch {
    Write-Host "`n[ERROR] Resource compilation error: $_" -ForegroundColor Red
    exit 1
}

# Build command
$buildCmd = "$compiler $cppStd $includeDir $warnings $($sources -join ' ') build/resources.o $output $libs -mwindows"

Write-Host "Compiling C++ sources..." -ForegroundColor Yellow
Write-Host $buildCmd -ForegroundColor Gray

try {
    Invoke-Expression $buildCmd
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "`n[SUCCESS] GUI build successful!" -ForegroundColor Green
        Write-Host "`nExecutable created at: build/unidisc_gui.exe" -ForegroundColor Cyan
        Write-Host "`nTo run the GUI, execute:" -ForegroundColor Yellow
        Write-Host "  .\build\unidisc_gui.exe" -ForegroundColor White
    } else {
        Write-Host "`n[ERROR] Build failed with errors" -ForegroundColor Red
        exit 1
    }
} catch {
    Write-Host "`n[ERROR] Build error: $_" -ForegroundColor Red
    exit 1
}
