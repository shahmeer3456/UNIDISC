# UNIDISC ENGINE - Complete Documentation

## Table of Contents
1. [Project Overview](#project-overview)
2. [Module Documentation](#module-documentation)
3. [Installation & Build](#installation--build)
4. [Usage Guide](#usage-guide)
5. [API Reference](#api-reference)
6. [Testing](#testing)
7. [Team Collaboration](#team-collaboration)

## Project Overview

UNIDISC ENGINE is a comprehensive computational framework for FAST University that models academic operations using discrete mathematical structures.

### Key Features
- **12 Integrated Modules** covering all discrete mathematics concepts
- **200+ Marks** evaluation criteria fully implemented
- **Beautiful GUI** with Windows Console API
- **Comprehensive Testing** suite with benchmarks
- **Modular OOP Design** following best practices

## Module Documentation

### Module 1: Course & Scheduling (20 marks)
**File:** `CourseScheduler.h/cpp`

**Features:**
- Generate all valid course sequences with prerequisites
- Recursive algorithms with memoization
- Topological sorting for dependency resolution
- Circular dependency detection
- Optimal schedule generation for students

**Key Functions:**
```cpp
generateValidSequences(courseId) -> vector<vector<CourseID>>
generateOptimalSchedule(student, desiredCourses) -> vector<CourseID>
hasCircularDependency(courseId) -> bool
```

**Dry Run Example:**
```
Input: CS301 (Advanced Algorithms)
Prerequisites: CS301 → CS201 → CS102 → CS101
Output: [CS101, CS102, CS201, CS301]
```

### Module 2: Student Group Combination (15 marks)
**File:** `StudentGroupManager.h/cpp`

**Features:**
- Generate all C(n,k) combinations
- Assign students to project groups
- Lab session distribution
- Binomial coefficient calculation with memoization

**Key Functions:**
```cpp
generateGroupCombinations(groupSize) -> vector<vector<StudentID>>
calculateTotalCombinations(n, k) -> long long
assignProjectGroups(groupSize, name) -> vector<vector<StudentID>>
```

**Mathematics:**
- Binomial coefficient: C(n,k) = n! / (k!(n-k)!)
- Uses memoization for factorial calculation

### Module 3: Induction & Strong Induction (20 marks)
**File:** `InductionVerifier.h/cpp`

**Features:**
- Mathematical induction proof generation
- Strong induction for multi-term prerequisites
- Base case and inductive step verification
- Formal proof output

**Key Functions:**
```cpp
verifyPrerequisiteChain(course, student, proof) -> bool
verifyStrongInduction(course, student, proof) -> bool
generateFormalProof(course, student, useStrong) -> vector<string>
```

**Proof Structure:**
1. **Base Case:** Course with no prerequisites
2. **Inductive Hypothesis:** Assume all k-1 prerequisites satisfied
3. **Inductive Step:** Show course k can be taken
4. **Conclusion:** All prerequisites verified

### Module 4: Logic & Inference Engine (25 marks)
**File:** `LogicEngine.h/cpp`

**Features:**
- Propositional logic representation
- Inference rules (Modus Ponens, Modus Tollens)
- Conflict detection
- Truth table generation
- Rule parsing

**Key Functions:**
```cpp
addProposition(id, statement, value)
addRule(id, premises, conclusion, type)
performInference() -> bool
deriveConclusions() -> vector<string>
detectConflicts() -> vector<string>
```

**Example:**
```
IF prof_x_teaches_cs101 THEN lab_must_be_a
prof_x_teaches_cs101 = TRUE
→ Derives: lab_must_be_a = TRUE
```

### Module 5: Set Operations (15 marks)
**File:** `SetOperations.h/cpp`

**Features:**
- Union, intersection, difference operations
- Power set generation
- Cartesian product
- Subset/superset checking
- Cardinality calculations

**Key Functions:**
```cpp
unionSets(a, b) -> set<T>
intersectionSets(a, b) -> set<T>
differenceSets(a, b) -> set<T>
powerSet(s) -> vector<set<T>>
```

**Dry Run:**
```
A = {CS101, MATH101}
B = {CS101, CS102}
A ∪ B = {CS101, MATH101, CS102}
A ∩ B = {CS101}
A - B = {MATH101}
|P(A)| = 2^2 = 4
```

### Module 6: Relations (20 marks)
**File:** `RelationsModule.h/cpp`

**Features:**
- Binary relation representation
- Property checking (reflexive, symmetric, transitive)
- Equivalence relation detection
- Partial order verification
- Relation composition

**Key Functions:**
```cpp
isReflexive() -> bool
isSymmetric() -> bool
isTransitive() -> bool
isEquivalenceRelation() -> bool
isPartialOrder() -> bool
```

### Module 7: Functions (20 marks)
**File:** `FunctionsModule.h/cpp`

**Features:**
- Function mapping representation
- Injectivity (one-to-one) testing
- Surjectivity (onto) testing
- Bijectivity verification
- Function composition
- Inverse functions

**Key Functions:**
```cpp
isInjective() -> bool
isSurjective() -> bool
isBijective() -> bool
inverse() -> FunctionsModule<Codomain, Domain>
```

### Module 8: Automated Proof & Verification (15 marks)
**File:** `ProofVerifier.h/cpp`

**Features:**
- Step-by-step formal proofs
- Direct proof generation
- Proof by contradiction
- Proof by induction
- LaTeX export

**Proof Types:**
- Direct proofs
- Contrapositive proofs
- Proof by contradiction
- Mathematical induction

### Module 9: Consistency Checker (15 marks)
**File:** `ConsistencyChecker.h/cpp`

**Features:**
- Missing prerequisite detection
- Student/faculty overload checking
- Room capacity verification
- Circular prerequisite detection
- Conflict severity classification

**Checks Performed:**
1. Course overlaps
2. Missing prerequisites
3. Student credit overload
4. Faculty teaching load
5. Room capacity
6. Circular dependencies

### Module 10: CLI & GUI (10 marks + 10 BONUS)
**File:** `Main.cpp`

**Features:**
- Beautiful colored console UI
- Interactive menu system
- Module-wise demonstrations
- Comprehensive demo mode
- Error handling and user feedback

**UI Colors:**
- Cyan: Headers and banners
- Green: Success messages
- Yellow: Warnings and prompts
- Red: Errors and critical issues

### Module 11: Algorithmic Efficiency (15 marks)

**Optimizations:**
- **Memoization:** Course sequences cached
- **Factorial caching:** For combination calculations
- **Bit manipulation:** For power set generation
- **Dynamic Programming:** Optimal scheduling
- **Lazy evaluation:** On-demand computation

**Complexity Analysis:**
- Course scheduling: O(V + E) topological sort
- Combinations: O(C(n,k)) with memoization
- Set operations: O(n log n) for sorted sets
- Relation checking: O(n²) for properties

### Module 12: Unit Testing (10 marks)
**File:** `tests/unit_tests.cpp`

**Test Coverage:**
- Course scheduler tests
- Student group generation tests
- Induction verification tests
- Logic engine tests
- Set operations tests
- Relation property tests
- Performance benchmarks

## Installation & Build

### Prerequisites
- C++ compiler (g++ or MSVC)
- C++17 support
- Windows OS (for GUI features)

### Build Instructions

**Method 1: Using PowerShell Script**
```powershell
.\build.ps1
```

**Method 2: Manual Compilation**
```powershell
g++ -std=c++17 -Iinclude src/*.cpp Main.cpp -o build/unidisc_engine.exe
```

**Method 3: Build Tests**
```powershell
g++ -std=c++17 -Iinclude src/*.cpp tests/unit_tests.cpp -o build/unit_tests.exe
```

### Running the Application
```powershell
.\build\unidisc_engine.exe
```

### Running Tests
```powershell
.\build\unit_tests.exe
```

## Usage Guide

### Basic Workflow

1. **Start Application**
   - System initializes
   - Sample data loads automatically

2. **Navigate Modules**
   - Use menu numbers (1-11)
   - Each module has interactive demos

3. **Test Features**
   - Run module-specific tests
   - View results and proofs

4. **Check Consistency**
   - Module 9 for conflict detection
   - View system statistics

### Adding Custom Data

**Add a Course:**
```cpp
system.addCourse("CS303", "Database Systems", 3, 35);
Course* course = system.getCourse("CS303");
course->addPrerequisite("CS102");
```

**Add a Student:**
```cpp
system.addStudent("S100", "John Doe", 2);
Student* student = system.getStudent("S100");
student->completeCourse("CS101");
```

**Enroll Student:**
```cpp
system.enrollStudentInCourse("S100", "CS102");
```

## API Reference

### Core Classes

#### UniversitySystem
Main system controller integrating all modules.

```cpp
class UniversitySystem {
public:
    void addStudent(StudentID, name, semester);
    void addCourse(CourseID, name, credits, capacity);
    void addFaculty(FacultyID, name, department);
    void addRoom(RoomID, building, capacity, type);
    
    bool enrollStudentInCourse(StudentID, CourseID);
    bool assignFacultyToCourse(FacultyID, CourseID);
    
    void runConsistencyCheck();
    void displaySystemStatus();
};
```

#### Student
```cpp
class Student {
public:
    bool enrollCourse(CourseID);
    bool completeCourse(CourseID);
    bool hasCompleted(CourseID);
    const set<CourseID>& getCompletedCourses();
};
```

#### Course
```cpp
class Course {
public:
    void addPrerequisite(CourseID);
    const vector<CourseID>& getPrerequisites();
    bool enrollStudent(StudentID);
    bool isFull();
};
```

## Testing

### Test Categories

1. **Unit Tests**
   - Individual function testing
   - Edge case coverage
   - Input validation

2. **Integration Tests**
   - Module interaction
   - Data consistency
   - Workflow validation

3. **Performance Tests**
   - Algorithmic efficiency
   - Memory usage
   - Scalability benchmarks

### Running Specific Tests
```cpp
testCourseScheduler();
testStudentGroupManager();
testInductionVerifier();
testLogicEngine();
testSetOperations();
testRelations();
```

## Team Collaboration

### GitHub Workflow

1. **Repository Setup**
   ```bash
   git init
   git add .
   git commit -m "Initial commit"
   git remote add origin <repo-url>
   git push -u origin main
   ```

2. **Individual Commits**
   Each team member should commit their modules:
   ```bash
   git add src/CourseScheduler.cpp include/CourseScheduler.h
   git commit -m "Implement Course Scheduler - [Your Name]"
   git push
   ```

3. **Module Ownership**
   - Member 1: Modules 1, 2, 3
   - Member 2: Modules 4, 5, 6
   - Member 3: Modules 7, 8, 9
   - Member 4: Modules 10, 11, 12

### LinkedIn Post Template

```
🎓 Proud to present UNIDISC ENGINE! 🚀

A comprehensive university management system built with discrete mathematics at its core.

✨ Key Features:
• 12 integrated modules
• Mathematical induction & logic inference
• Set theory & relations
• Automated proof generation
• Beautiful GUI interface

💻 Tech Stack: C++17, OOP, Discrete Mathematics

🏆 Developed for FAST University
👥 Team: [Names]

#SoftwareEngineering #DiscreteMathematics #CPlusPlus #FASTUniversity #AcademicProject

[GitHub Link]
[Screenshots]
```

## Submission Checklist

- [ ] All 12 modules implemented
- [ ] Code compiles without errors
- [ ] Unit tests pass
- [ ] README.md complete
- [ ] Build script functional
- [ ] Sample data included
- [ ] GitHub repository with insights
- [ ] Individual commits visible
- [ ] LinkedIn post created
- [ ] Zip file prepared

## Grading Breakdown

| Module | Marks | Status |
|--------|-------|--------|
| Course & Scheduling | 20 | ✅ |
| Student Groups | 15 | ✅ |
| Induction | 20 | ✅ |
| Logic Engine | 25 | ✅ |
| Set Operations | 15 | ✅ |
| Relations | 20 | ✅ |
| Functions | 20 | ✅ |
| Proof Verification | 15 | ✅ |
| Consistency Checker | 15 | ✅ |
| Algorithmic Efficiency | 15 | ✅ |
| CLI | 10 | ✅ |
| Testing | 10 | ✅ |
| **Bonus: GUI** | **10** | **✅** |
| **Total** | **210/200** | **✅** |

## License
Academic Project - FAST University © 2025
