# UNIDISC ENGINE - AI Agent Instructions

## Project Overview
Discrete mathematics educational framework modeling FAST University operations. C++17 codebase implementing 12 computational modules covering mathematical induction, logic, sets, relations, functions, and automated proofs. Features **file-based CSV data persistence** and **Windows GUI application** with tabbed interface for entity management.

## Architecture

### Central Controller Pattern
`UniversitySystem` (singleton-like) aggregates all modules. Access module instances via getter methods:
```cpp
system.getCourseScheduler()->generateValidSequences("CS301");
system.getLogicEngine()->performInference();
```

### Data Persistence Layer
`FileHandler` provides CSV-based storage for all entities. Data stored in `data/` directory:
- `students.csv` - Student records with semester info
- `courses.csv` - Course details with prerequisites
- `faculty.csv` - Faculty information
- `rooms.csv` - Room capacity and types
- `enrollments.csv` - Student-course enrollments and completions
- `assignments.csv` - Faculty-course assignments

Load/save operations:
```cpp
system->saveAllData();  // Persist all to CSV files
system->loadAllData();  // Restore from CSV files
system->hasDataFiles(); // Check if data directory exists
```

### Entity Hierarchy
Four base entities (`Student`, `Course`, `Faculty`, `Room`) stored in `std::map<ID, Entity*>` within UniversitySystem. All IDs are string type aliases defined in `Common.h`:
```cpp
using StudentID = std::string;  // Pattern: "S001"
using CourseID = std::string;   // Pattern: "CS101"
```

**Critical method names:**
- Use `getID()` not `getId()` for all entities
- Use `getAssignedCourses()` for Faculty, not `getCourses()`
- Use `getCompletedCourses()` and `getEnrolledCourses()` for Students

### Template-Based Generic Modules
`SetOperations<T>` and `RelationsModule<T>` use templates for type-agnostic discrete math operations. Instantiate with type aliases:
```cpp
using StudentSet = SetOperations<StudentID>;
using StudentCourseRelation = RelationsModule<std::pair<StudentID, CourseID>>;
```

## Build & Run Workflow

**GUI Build command:** `.\build_gui.ps1` (Recommended - compiles resources + 14 src files + MainGUI.cpp)

**CLI Build command:** `.\build.ps1` (Legacy - compiles 14 src files + Main.cpp)

**Manual GUI compilation if script fails:**
```powershell
windres resources.rc -O coff -o build/resources.o
g++ -std=c++17 -Iinclude src/*.cpp MainGUI.cpp build/resources.o -o build/unidisc_gui.exe -lgdi32 -lcomctl32 -lcomdlg32 -mwindows
```

**Manual CLI compilation:**
```powershell
g++ -std=c++17 -Iinclude src/*.cpp Main.cpp -o build/unidisc_engine.exe
```

**Tests:** Compile `tests/unit_tests.cpp` with all src files, run executable.

**Critical:** 
- GUI version uses Win32 API (`MainGUI.cpp`, ANSI strings, no Unicode)
- CLI version uses Windows Console API (`Main.cpp`, colored UI via `windows.h`)
- Both are Windows-specific

## File Handling System

### CSV Format
All data files use CSV with headers. Special characters (commas, quotes) are escaped:
```csv
StudentID,Name,Semester
S001,"Alice Johnson",3
```

Prerequisites in courses use semicolon separator:
```csv
CourseID,Name,Credits,Capacity,Prerequisites
CS301,"Advanced Algorithms",3,35,"CS201;CS102;CS101"
```

### FileHandler Usage Pattern
```cpp
FileHandler fileHandler("data");  // Create with directory
fileHandler.initialize();         // Create directory structure
fileHandler.saveStudents(students);
fileHandler.loadCourses(courses);
```

### CSV Escaping
- `escapeCsv()` - Wraps values with commas/quotes in double quotes
- `unescapeCsv()` - Removes escaping when reading
- `parseLine()` - Respects quoted fields during tokenization

## Code Conventions

### Header/Implementation Split
- Headers in `include/` declare classes with inline utility functions
- Implementation in `src/` contains method bodies
- `Common.h` provides shared type aliases, forward declarations, `Utils` namespace
- `FileHandler.h/cpp` - New data persistence layer

### Naming Patterns
- Classes: PascalCase (`CourseScheduler`, `LogicEngine`, `FileHandler`)
- Methods: camelCase (`generateValidSequences`, `hasCircularDependency`)
- Private helpers: camelCase with "Helper" suffix (`generateSequencesHelper`)
- Member variables: camelCase (no prefixes like `m_`)

### Memory Management
Manual `new`/`delete` used for entity storage (raw pointers in maps). UniversitySystem destructor cleans up. When adding entities, caller doesn't own pointer after passing to system.

**Important:** FileHandler loads create new entities - ensure cleanup before reload.

### Error Handling
Generally returns `bool` or `nullptr` for failures. Minimal exceptions - validate inputs and return false rather than throwing.

FileHandler operations return `bool` for success/failure with console error messages via `std::cerr`.

## Module Integration Patterns

### Memoization for Recursive Algorithms
`CourseScheduler` caches course sequences in `std::map<CourseID, std::vector<std::vector<CourseID>>> memoizedSequences`. Check cache before recursing:
```cpp
if (memoizedSequences.count(courseId)) return memoizedSequences[courseId];
```

### Prerequisite Chain Validation
Topological sort with recursion stack for cycle detection. Pattern in `CourseScheduler::topologicalSortUtil` - track `visited` and `recursionStack` sets separately.

### Discrete Math Implementations
- **Induction proofs:** Base case + inductive step verification in `InductionVerifier`
- **Logic inference:** Modus Ponens/Tollens using proposition maps in `LogicEngine`
- **Set operations:** STL `std::set` with algorithms like `std::set_union`, `std::set_intersection`
- **Relations:** Store as `std::set<std::pair<T, T>>`, check properties via nested loops

### File-Based Workflows
1. **Initialization:** System checks `hasDataFiles()` on startup
2. **First run:** If no files exist, calls `loadSampleData()` then `saveAllData()`
3. **Subsequent runs:** Calls `loadAllData()` to restore state
4. **Updates:** User modifications auto-save or manual via `saveAllData()`

## Console UI System (Main.cpp)

Uses Windows Console API color codes (don't use ANSI escapes):
```cpp
setColor(11);  // Cyan for headers
setColor(10);  // Green for success
setColor(12);  // Red for errors
```

Banner, menus, module demos follow clearScreen → setColor → printHeader pattern. Always reset to color 7 (white) after colored output.

## GUI System (MainGUI.cpp - FULLY IMPLEMENTED)

Win32 API-based graphical interface with:
- **Tab control** for Students, Courses, Faculty, Rooms, Modules, Enrollments
- **ListView** for data display with columns and item selection
- **CRUD buttons:** Add, Delete, Refresh
- **File operations:** Save All, Load All
- **Module runner** for discrete math demonstrations via dialog
- **Dialog boxes:** Add Student, Add Course, Add Faculty, Add Room (complete with validation)
- **Auto-save:** All CRUD operations automatically call `universitySystem->saveAllData()`

**Important Implementation Details:**
- Uses ANSI strings (`char*`, `LPSTR`) NOT Unicode (`wchar_t*`, `LPWSTR`)
- Window class name: `"UnidiscEngineClass"` (ANSI, no L"" prefix)
- Global variable: `UniversitySystem* universitySystem` (renamed from `system` to avoid stdlib conflict)
- Resource file: `resources.rc` compiled with `windres` to `build/resources.o`
- Resource IDs defined in `resource.h` (IDD_ADD_STUDENT, IDC_EDIT_ID, etc.)
- Static labels use `-1` instead of `IDC_STATIC` for windres compatibility

**Dialog Procedures:**
- `AddStudentDlgProc` - Handles Add Student dialog (ID, Name, Semester)
- `AddCourseDlgProc` - Handles Add Course dialog (ID, Name, Credits, Capacity, Prerequisites)
- `AddFacultyDlgProc` - Handles Add Faculty dialog (ID, Name, Department)
- `AddRoomDlgProc` - Handles Add Room dialog (ID, Building, Capacity, Type)
- `ModuleDlgProc` - Handles Module Runner dialog for executing discrete math demos

**ListView Population:**
- `InitializeListView()` - Sets up columns for each tab
- `PopulateListView()` - Fills ListView from `universitySystem->getAllStudents()` etc.
- Uses `WStringToString()` helper for wide→ANSI conversion where needed

**Build Requirements:**
- Link against: `gdi32.lib`, `comctl32.lib`, `comdlg32.lib`
- Compiler flag: `-mwindows` to suppress console window
- Resource compilation: `windres resources.rc -O coff -o build/resources.o`

## Testing Approach

`tests/unit_tests.cpp` uses custom `TestRunner` class (not external framework). Pattern:
```cpp
TestRunner tests;
tests.test("Description", condition);
tests.summary();  // Print pass/fail counts
```

Add tests for new features to verify discrete math correctness (e.g., validate C(n,k) calculations, check relation properties).

**File I/O testing:** Verify save/load round-trips preserve data integrity.

## Common Tasks

### Adding a New Module
1. Create `include/ModuleName.h` with class declaration
2. Create `src/ModuleName.cpp` with implementations
3. Add instance to `UniversitySystem` private members
4. Add getter method in `UniversitySystem.h`
5. Update `build.ps1` source list
6. Add demo function in `Main.cpp` menu

### Adding Entity Types
1. Define type alias in `Common.h`
2. Create class files with `getID()` method
3. Add storage map to UniversitySystem
4. Implement add/get methods
5. Add FileHandler save/load methods
6. Update CSV file format

### Extending Discrete Math Operations
For sets/relations, add template method to existing class. For new proof types, extend `ProofVerifier` with new proof strategy.

### Working with File Data
```cpp
// Add new entity
system->addStudent("S100", "New Student", 1);
system->saveAllData();  // Persist

// Modify entity
Student* s = system->getStudent("S100");
s->completeCourse("CS101");
system->saveAllData();  // Save changes

// Reload
system->loadAllData();  // Restore from files
```

## Documentation Standards

Each header includes module number and marks in comment:
```cpp
// Module 1: Course & Scheduling Module (20 marks)
```

Function comments describe algorithm approach (e.g., "Uses topological sort", "Applies memoization"). See existing headers for style.

## Performance Optimizations

- Factorial caching in `StudentGroupManager` for combination calculations
- Memoized sequences in `CourseScheduler` to avoid redundant DFS
- STL containers chosen for operation complexity (map for O(log n) lookup, unordered_map for O(1))
- Bit manipulation for power set generation in `SetOperations`
- CSV parsing with quote-aware tokenization

## Key Files for Context

- `include/UniversitySystem.h` - Central integration point, all module access
- `include/Common.h` - Shared types, utilities, forward declarations
- `include/FileHandler.h` - Data persistence interface
- `src/FileHandler.cpp` - CSV read/write implementation
- `Main.cpp` - CLI flow, menu system, module demonstrations
- `MainGUI.cpp` - Win32 GUI skeleton (partial implementation)
- `build.ps1` - Complete build configuration
- `README.md` - Feature overview, quick start, grading breakdown

## Data Directory Structure

```
data/
├── students.csv        # StudentID, Name, Semester
├── courses.csv         # CourseID, Name, Credits, Capacity, Prerequisites
├── faculty.csv         # FacultyID, Name, Department
├── rooms.csv           # RoomID, Building, Capacity, Type
├── enrollments.csv     # StudentID, CourseID, Status (enrolled/completed)
└── assignments.csv     # FacultyID, CourseID
```

Auto-created on first run. Safe to delete for data reset - will recreate with sample data.

