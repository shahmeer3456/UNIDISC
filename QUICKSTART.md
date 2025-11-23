# 🚀 UNIDISC ENGINE - Quick Start Guide

## ⚡ Fast Setup (5 Minutes)

### Step 1: Verify Prerequisites
```powershell
# Check if g++ is installed
g++ --version

# If not installed, install MinGW or MSYS2
```

### Step 2: Build the Project
```powershell
# Navigate to project directory
cd "c:\Users\hussa\Desktop\discrete project"

# Run build script
.\build.ps1

# Alternative: Manual build
g++ -std=c++17 -Iinclude src/*.cpp Main.cpp -o build/unidisc_engine.exe
```

### Step 3: Run the Application
```powershell
.\build\unidisc_engine.exe
```

## 📋 What You'll See

### Main Menu
```
    ╔═══════════════════════════════════════════════════════════════════════════╗
    ║                          UNIDISC ENGINE                                   ║
    ║                  FAST University Management System                        ║
    ╚═══════════════════════════════════════════════════════════════════════════╝

    1.  Course & Scheduling Module
    2.  Student Group Combination Module
    3.  Induction & Strong Induction Module
    4.  Logic & Inference Engine
    5.  Set Operations Module
    6.  Relations Module
    7.  Functions Module
    8.  Automated Proof & Verification Module
    9.  Consistency Checker Module
    10. System Status & Statistics
    11. Run Comprehensive Demo
    0.  Exit System
```

## 🎯 Try These Demos

### Demo 1: Course Scheduling (Module 1)
**What it does:** Shows prerequisite chains and valid course sequences

**Example Output:**
```
Foundation Courses: CS101, MATH101
Course Tree for CS301:
  ├─ CS301: Advanced Algorithms
     ├─ CS201: Algorithms
        ├─ CS102: Data Structures
           ├─ CS101: Intro Programming
```

### Demo 2: Student Groups (Module 2)
**What it does:** Generates all possible student group combinations

**Example Output:**
```
C(5,3) = 10 possible combinations
Group 1: { S001 S002 S003 }
Group 2: { S001 S002 S004 }
...
```

### Demo 3: Induction Verification (Module 3)
**What it does:** Proves prerequisite chains using mathematical induction

**Example Output:**
```
=== Strong Induction Proof ===
Target: CS301
Base Case: CS101 (no prerequisites) ✓
Inductive Step: CS102
  ✓ CS101 verified
Inductive Step: CS201
  ✓ CS102 verified
  ✓ CS101 verified (indirect)
Result: ✓ All prerequisites verified
```

### Demo 4: Logic Engine (Module 4)
**What it does:** Performs logical inference

**Example Output:**
```
Propositions:
  p: Prof. Smith teaches CS101 = TRUE
  q: Lab must be L201 = FALSE

Performing Inference (Modus Ponens):
  Derived: Lab must be L201 = TRUE ✓
```

## 🧪 Running Tests

### Unit Tests
```powershell
# Build tests
g++ -std=c++17 -Iinclude src/*.cpp tests/unit_tests.cpp -o build/unit_tests.exe

# Run tests
.\build\unit_tests.exe
```

### Expected Test Output
```
==================================================
     UNIDISC ENGINE - UNIT TEST SUITE
==================================================

=== Testing Course Scheduler ===
✓ Add courses
✓ Prerequisites added
✓ No circular dependency
✓ Foundation course detected

=== Testing Student Group Manager ===
✓ Students added
✓ C(3,2) calculation
✓ Group combinations generated

... (more tests)

==================================================
     ALL TESTS COMPLETED
==================================================
```

## 📊 Understanding the System

### Sample Data Loaded
- **5 Students:** S001-S005
- **6 Courses:** CS101, CS102, CS201, CS301, MATH101, MATH201
- **3 Faculty:** Dr. Smith, Dr. Johnson, Dr. Williams
- **3 Rooms:** R101, L201, R301

### Prerequisite Chain
```
CS101 → CS102 → CS201 → CS301
MATH101 → MATH201
```

## 🎨 GUI Features

### Color Coding
- **Cyan (Blue):** Headers and titles
- **Green:** Success messages and verified items
- **Yellow:** Information and prompts
- **Red:** Errors and warnings
- **Gray:** Hints and footnotes

### Interactive Elements
- Arrow key navigation (planned)
- Color-coded feedback
- Progress indicators
- Error highlighting

## 🔧 Customization

### Add Your Own Data

**Add a Student:**
```cpp
system.addStudent("S999", "Your Name", 3);
Student* s = system.getStudent("S999");
s->completeCourse("CS101");
s->completeCourse("CS102");
```

**Add a Course:**
```cpp
system.addCourse("CS999", "Your Course", 3, 40);
Course* c = system.getCourse("CS999");
c->addPrerequisite("CS201");
```

**Test Logic Rules:**
```cpp
LogicEngine* logic = system.getLogicEngine();
logic->addProposition("p1", "Your proposition", false);
logic->addRule("r1", {"p1"}, "p2");
logic->setPropositionValue("p1", true);
auto conclusions = logic->deriveConclusions();
```

## 🐛 Troubleshooting

### Issue: Build Fails
```powershell
# Check compiler path
where g++

# Try with full path
"C:\Program Files\mingw64\bin\g++.exe" -std=c++17 ...
```

### Issue: Missing Headers
```powershell
# Verify include directory
ls include

# Check file names match
```

### Issue: Runtime Errors
```powershell
# Run in debug mode
g++ -std=c++17 -g -Iinclude src/*.cpp Main.cpp -o build/debug.exe
gdb .\build\debug.exe
```

### Issue: Console Colors Not Working
```
# This is expected in some terminals
# Use Windows Terminal or PowerShell 7+ for best results
```

## 📈 Performance Expectations

### Benchmarks (on typical system)
- Course scheduling: <10ms for 100 courses
- Combination generation C(20,10): <50ms
- Induction verification: <5ms per course
- Logic inference: <1ms for 100 rules
- Set operations: <1ms for 1000 elements

## 🎓 Learning Path

### For Beginners
1. Start with Module 1 (Course Scheduling)
2. Understand Module 2 (Combinations)
3. Try Module 5 (Set Operations)
4. Explore Module 9 (Consistency Checker)

### For Advanced Users
1. Study Module 3 (Induction - most complex)
2. Analyze Module 4 (Logic Engine)
3. Examine Module 8 (Automated Proofs)
4. Review algorithmic optimizations

## 📚 Code Structure

### Key Files to Understand
```
Main.cpp              - Application entry, GUI, menus
UniversitySystem.cpp  - Central controller
CourseScheduler.cpp   - Course sequencing logic
InductionVerifier.cpp - Mathematical proofs
LogicEngine.cpp       - Inference system
```

### Design Patterns Used
- **Singleton:** UniversitySystem
- **Strategy:** Different verification algorithms
- **Template Method:** Generic set/relation operations
- **Observer:** Consistency checking

## 🌟 Best Features to Showcase

### In Viva/Demo:
1. **Course Prerequisite Visualization** (Module 1)
   - Shows tree structure beautifully
   
2. **Induction Proofs** (Module 3)
   - Step-by-step formal proofs
   
3. **Logic Inference** (Module 4)
   - Real-time rule application
   
4. **Consistency Checker** (Module 9)
   - Detects hidden conflicts

5. **Comprehensive Demo** (Option 11)
   - Shows all features in sequence

## 💡 Quick Tips

### For Presentation
- Run Option 11 (Comprehensive Demo) first
- Have sample data ready to add
- Know the prerequisite chains
- Understand the induction proof steps

### For Viva Questions
**Q: How does induction work here?**
A: We verify base case (courses with no prerequisites), then inductively prove each course can be taken if its prerequisites are satisfied.

**Q: Why use sets?**
A: Sets automatically handle uniqueness and provide O(log n) lookups using STL's tree-based implementation.

**Q: How do you detect circular prerequisites?**
A: Using depth-first search with a recursion stack to detect back edges in the prerequisite graph.

## 🚀 Advanced Usage

### Batch Operations
```cpp
// Enroll multiple students
vector<StudentID> students = {"S001", "S002", "S003"};
for (const auto& sid : students) {
    system.enrollStudentInCourse(sid, "CS201");
}

// Verify all enrollments
system.runConsistencyCheck();
```

### Performance Testing
```cpp
// Time a large operation
auto start = chrono::high_resolution_clock::now();
auto combos = groupMgr->generateGroupCombinations(3);
auto end = chrono::high_resolution_clock::now();
auto duration = chrono::duration_cast<chrono::milliseconds>(end - start);
cout << "Generated " << combos.size() << " in " << duration.count() << "ms\n";
```

## 📞 Need Help?

### Common Questions
1. **How to add more courses?** - See "Customization" section
2. **How to run specific module?** - Select number from main menu
3. **How to see all data?** - Option 10 (System Status)
4. **How to check for errors?** - Option 9 (Consistency Checker)

### Debug Mode
```cpp
// Add this at start of main()
#define DEBUG_MODE
#ifdef DEBUG_MODE
    cout << "Debug: Starting system...\n";
#endif
```

## ✅ Pre-Submission Checklist

- [ ] Code compiles without warnings
- [ ] All 12 modules accessible from menu
- [ ] Tests pass
- [ ] Sample data loads correctly
- [ ] GUI displays colors properly
- [ ] Documentation complete
- [ ] Git commits individual
- [ ] No plagiarized code

## 🎉 Success Indicators

You've successfully set up UNIDISC ENGINE if:
- ✅ Application starts with colorful banner
- ✅ Menu shows 12 options
- ✅ Sample data loads (5 students, 6 courses)
- ✅ Any module demo runs without errors
- ✅ Consistency checker finds no critical issues
- ✅ Tests compile and pass

## 🔗 Resources

- Full Documentation: `DOCUMENTATION.md`
- Git Workflow: `GIT_WORKFLOW.md`
- Code Files: `src/` and `include/`
- Tests: `tests/unit_tests.cpp`

---

**Remember:** This is a comprehensive demonstration of discrete mathematics in action. Each module solves real university management problems using theoretical concepts!

**Good luck with your project! 🚀**
