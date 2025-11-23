# Build script for UNIDISC ENGINE
# Compile all source files and create executable

Write-Host "Building UNIDISC ENGINE..." -ForegroundColor Cyan

# Create build directory
if (-not (Test-Path "build")) {
    New-Item -ItemType Directory -Path "build" | Out-Null
}

# Compiler settings
$compiler = "g++"
$cppStd = "-std=c++17"
$includeDir = "-Iinclude"
$warnings = "-Wall -Wextra"
$output = "-o build/unidisc_engine.exe"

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
    "Main.cpp"
)

# Build command
$buildCmd = "$compiler $cppStd $includeDir $warnings $($sources -join ' ') $output"

Write-Host "Compiling..." -ForegroundColor Yellow
Write-Host $buildCmd -ForegroundColor Gray

try {
    Invoke-Expression $buildCmd
    
    if ($LASTEXITCODE -eq 0) {
        Write-Host "`n[SUCCESS] Build successful!" -ForegroundColor Green
        Write-Host "`nExecutable created at: build/unidisc_engine.exe" -ForegroundColor Cyan
        Write-Host "`nTo run the program, execute:" -ForegroundColor Yellow
        Write-Host "  .\build\unidisc_engine.exe" -ForegroundColor White
    } else {
        Write-Host "`n[ERROR] Build failed with errors" -ForegroundColor Red
        exit 1
    }
} catch {
    Write-Host "`n[ERROR] Build error: $_" -ForegroundColor Red
    exit 1
}
