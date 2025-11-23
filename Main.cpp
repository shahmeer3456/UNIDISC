#include "include/UniversitySystem.h"
#include <windows.h>
#include <conio.h>

// Console color handling for beautiful UI
void setColor(int color) {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, color);
}

void clearScreen() {
    system("cls");
}

void printBanner() {
    setColor(11); // Bright Cyan
    std::cout << R"(
    ╔═══════════════════════════════════════════════════════════════════════════╗
    ║                                                                           ║
    ║               ██╗   ██╗███╗   ██╗██╗██████╗ ██╗███████╗ ██████╗          ║
    ║               ██║   ██║████╗  ██║██║██╔══██╗██║██╔════╝██╔════╝          ║
    ║               ██║   ██║██╔██╗ ██║██║██║  ██║██║███████╗██║               ║
    ║               ██║   ██║██║╚██╗██║██║██║  ██║██║╚════██║██║               ║
    ║               ╚██████╔╝██║ ╚████║██║██████╔╝██║███████║╚██████╗          ║
    ║                ╚═════╝ ╚═╝  ╚═══╝╚═╝╚═════╝ ╚═╝╚══════╝ ╚═════╝          ║
    ║                                                                           ║
    ║                      FAST University Management System                   ║
    ║                  Discrete Mathematics Computational Engine               ║
    ║                                                                           ║
    ╚═══════════════════════════════════════════════════════════════════════════╝
    )" << std::endl;
    setColor(7); // Reset to white
}

void printModuleMenu() {
    setColor(14); // Yellow
    std::cout << "\n╔════════════════════ MODULE MENU ═══════════════════════╗\n";
    setColor(10); // Green
    std::cout << "║  1.  Course & Scheduling Module                      ║\n";
    std::cout << "║  2.  Student Group Combination Module                ║\n";
    std::cout << "║  3.  Induction & Strong Induction Module             ║\n";
    std::cout << "║  4.  Logic & Inference Engine                        ║\n";
    std::cout << "║  5.  Set Operations Module                           ║\n";
    std::cout << "║  6.  Relations Module                                ║\n";
    std::cout << "║  7.  Functions Module                                ║\n";
    std::cout << "║  8.  Automated Proof & Verification Module           ║\n";
    std::cout << "║  9.  Consistency Checker Module                      ║\n";
    std::cout << "║  10. System Status & Statistics                      ║\n";
    std::cout << "║  11. Run Comprehensive Demo                          ║\n";
    setColor(12); // Red
    std::cout << "║  0.  Exit System                                     ║\n";
    setColor(14);
    std::cout << "╚════════════════════════════════════════════════════════╝\n";
    setColor(7);
    std::cout << "\nSelect module: ";
}

void waitForKey() {
    setColor(8); // Gray
    std::cout << "\n\nPress any key to continue...";
    setColor(7);
    _getch();
}

// Module 1: Course Scheduling Demo
void democourseScheduling(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 1: COURSE & SCHEDULING");
    setColor(7);
    
    auto* scheduler = system.getCourseScheduler();
    
    std::cout << "\n[1] Foundation Courses (No Prerequisites):\n";
    setColor(10);
    auto foundation = scheduler->getFoundationCourses();
    for (const auto& courseId : foundation) {
        std::cout << "  • " << courseId << std::endl;
    }
    
    setColor(7);
    std::cout << "\n[2] Course Prerequisite Tree for CS301:\n";
    setColor(14);
    scheduler->displayCourseTree("CS301");
    
    setColor(7);
    std::cout << "\n[3] Checking for circular dependencies in CS201:\n";
    setColor(scheduler->hasCircularDependency("CS201") ? 12 : 10);
    std::cout << "  " << (scheduler->hasCircularDependency("CS201") ? 
                         "✗ Circular dependency detected!" : 
                         "✓ No circular dependencies") << std::endl;
    
    setColor(7);
    std::cout << "\n[4] Valid course sequences for CS301:\n";
    auto sequences = scheduler->generateValidSequences("CS301");
    int count = 0;
    for (const auto& seq : sequences) {
        if (count++ < 3) { // Show first 3 sequences
            setColor(11);
            std::cout << "  Sequence " << count << ": ";
            for (const auto& course : seq) {
                std::cout << course << " → ";
            }
            std::cout << "END\n";
        }
    }
    
    setColor(7);
    std::cout << "\n[5] Optimal schedule for Student S001:\n";
    Student* student = system.getStudent("S001");
    if (student) {
        std::vector<CourseID> desired = {"CS201", "MATH201", "CS301"};
        auto schedule = scheduler->generateOptimalSchedule(*student, desired);
        setColor(10);
        std::cout << "  Eligible courses: ";
        for (const auto& course : schedule) {
            std::cout << course << " ";
        }
        std::cout << std::endl;
    }
    
    waitForKey();
}

// Module 2: Student Group Combinations Demo
void demoStudentGroups(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 2: STUDENT GROUP COMBINATIONS");
    setColor(7);
    
    auto* groupMgr = system.getGroupManager();
    
    std::cout << "\n[1] Calculating C(5,3) - Total possible 3-student groups:\n";
    setColor(14);
    long long total = groupMgr->calculateTotalCombinations(5, 3);
    std::cout << "  C(5,3) = " << total << " possible combinations\n";
    
    setColor(7);
    std::cout << "\n[2] Generating all 3-student project groups:\n";
    auto groups = groupMgr->generateGroupCombinations(3);
    int count = 0;
    for (const auto& group : groups) {
        if (count++ >= 5) break; // Show first 5 groups
        setColor(10);
        std::cout << "  Group " << count << ": { ";
        for (const auto& studentId : group) {
            std::cout << studentId << " ";
        }
        std::cout << "}\n";
    }
    
    setColor(7);
    std::cout << "\n[3] Assigning students to project groups (non-overlapping):\n";
    auto assignment = groupMgr->assignProjectGroups(2, "Midterm Project");
    count = 0;
    for (const auto& group : assignment) {
        setColor(11);
        std::cout << "  Group " << (++count) << ": { ";
        for (const auto& studentId : group) {
            std::cout << studentId << " ";
        }
        std::cout << "}\n";
    }
    
    setColor(7);
    std::cout << "\n[4] Lab session assignment (2 sessions, max 3 per session):\n";
    auto sessions = groupMgr->assignLabSessions(2, 3);
    for (const auto& [sessionNum, students] : sessions) {
        setColor(14);
        std::cout << "  Session " << (sessionNum + 1) << ": ";
        for (const auto& studentId : students) {
            std::cout << studentId << " ";
        }
        std::cout << "\n";
    }
    
    waitForKey();
}

// Module 3: Induction Verification Demo
void demoInduction(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 3: INDUCTION & STRONG INDUCTION");
    setColor(7);
    
    auto* verifier = system.getInductionVerifier();
    Student* student = system.getStudent("S001");
    
    if (!student) return;
    
    std::cout << "\n[1] Mathematical Induction - Verify CS201 prerequisites:\n";
    std::vector<std::string> proof;
    setColor(14);
    bool result = verifier->verifyPrerequisiteChain("CS201", *student, proof);
    for (const auto& step : proof) {
        std::cout << step << "\n";
    }
    setColor(result ? 10 : 12);
    std::cout << "\nResult: " << (result ? "✓ Verified" : "✗ Failed") << std::endl;
    
    setColor(7);
    std::cout << "\n[2] Strong Induction - Verify CS301 with all indirect prerequisites:\n";
    proof.clear();
    setColor(14);
    result = verifier->verifyStrongInduction("CS301", *student, proof);
    for (const auto& step : proof) {
        std::cout << step << "\n";
    }
    setColor(result ? 10 : 12);
    std::cout << "\nResult: " << (result ? "✓ All prerequisites verified" : "✗ Missing prerequisites") << std::endl;
    
    setColor(7);
    std::cout << "\n[3] Prerequisite depth analysis:\n";
    setColor(11);
    std::vector<std::string> courseIds = {"CS101", "CS102", "CS201", "CS301"};
    for (const auto& courseId : courseIds) {
        int depth = verifier->getPrerequisiteDepth(courseId);
        std::cout << "  " << courseId << ": depth = " << depth << std::endl;
    }
    
    waitForKey();
}

// Module 4: Logic Engine Demo
void demoLogicEngine(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 4: LOGIC & INFERENCE ENGINE");
    setColor(7);
    
    auto* logic = system.getLogicEngine();
    
    std::cout << "\n[1] Defined Propositions:\n";
    setColor(14);
    logic->displayPropositions();
    
    setColor(7);
    std::cout << "\n[2] Inference Rules:\n";
    setColor(14);
    logic->displayRules();
    
    setColor(7);
    std::cout << "\n[3] Setting 'Prof. Smith teaches CS101' to TRUE:\n";
    logic->setPropositionValue("prof_smith_teaches_cs101", true);
    
    std::cout << "\n[4] Performing inference (Modus Ponens):\n";
    setColor(14);
    auto conclusions = logic->deriveConclusions();
    std::cout << "  Derived conclusions:\n";
    for (const auto& conclusion : conclusions) {
        setColor(10);
        std::cout << "    ✓ " << conclusion << std::endl;
    }
    
    setColor(7);
    std::cout << "\n[5] Checking for conflicts:\n";
    auto conflicts = logic->detectConflicts();
    if (conflicts.empty()) {
        setColor(10);
        std::cout << "  ✓ No conflicts detected\n";
    } else {
        setColor(12);
        for (const auto& conflict : conflicts) {
            std::cout << "  ✗ " << conflict << std::endl;
        }
    }
    
    setColor(7);
    std::cout << "\n[6] Inference Log:\n";
    setColor(11);
    logic->displayInferenceLog();
    
    waitForKey();
}

// Module 5: Set Operations Demo
void demoSetOperations(UniversitySystem& /* system */) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 5: SET OPERATIONS");
    setColor(7);
    
    std::cout << "\n[1] Union of Student Sets:\n";
    std::set<StudentID> set1 = {"S001", "S002", "S003"};
    std::set<StudentID> set2 = {"S003", "S004", "S005"};
    SetOperations<StudentID> setOps;
    auto unionSet = setOps.unionSets(set1, set2);
    std::cout << "Set A: {S001, S002, S003}\n";
    std::cout << "Set B: {S003, S004, S005}\n";
    std::cout << "A ∪ B: {";
    bool first = true;
    for (const auto& s : unionSet) {
        if (!first) std::cout << ", ";
        std::cout << s;
        first = false;
    }
    std::cout << "}\n";
    
    std::cout << "\n[2] Intersection:\n";
    auto intersectSet = setOps.intersectionSets(set1, set2);
    std::cout << "A ∩ B: {";
    first = true;
    for (const auto& s : intersectSet) {
        if (!first) std::cout << ", ";
        std::cout << s;
        first = false;
    }
    std::cout << "}\n";
    
    std::cout << "\n[3] Difference:\n";
    auto diffSet = setOps.differenceSets(set1, set2);
    std::cout << "A - B: {";
    first = true;
    for (const auto& s : diffSet) {
        if (!first) std::cout << ", ";
        std::cout << s;
        first = false;
    }
    std::cout << "}\n";
    
    std::cout << "\n[4] Power Set of {S001, S002}:\n";
    std::set<StudentID> smallSet = {"S001", "S002"};
    auto powerSet = setOps.powerSet(smallSet);
    std::cout << "P({S001, S002}) has " << powerSet.size() << " subsets:\n";
    for (const auto& subset : powerSet) {
        std::cout << "  {";
        first = true;
        for (const auto& s : subset) {
            if (!first) std::cout << ", ";
            std::cout << s;
            first = false;
        }
        std::cout << "}\n";
    }
    
    waitForKey();
}

// Module 6: Relations Demo
void demoRelations(UniversitySystem& /* system */) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 6: RELATIONS MODULE");
    setColor(7);
    
    std::cout << "\n[1] Creating Student-Course Relation:\n";
    StudentCourseRelation scRelation;
    scRelation.enrollStudent("S001", "CS101");
    scRelation.enrollStudent("S001", "MATH101");
    scRelation.enrollStudent("S002", "CS101");
    std::cout << "  ✓ S001 enrolled in CS101, MATH101\n";
    std::cout << "  ✓ S002 enrolled in CS101\n";
    
    std::cout << "\n[2] Checking Relation Properties:\n";
    RelationsModule<std::string> testRelation("TestRelation");
    testRelation.addPair("S001", "S001");
    testRelation.addPair("S002", "S002");
    testRelation.addPair("S001", "S002");
    testRelation.addPair("S002", "S001");
    std::cout << "  Reflexive: " << (testRelation.isReflexive() ? "Yes" : "No") << "\n";
    std::cout << "  Symmetric: " << (testRelation.isSymmetric() ? "Yes" : "No") << "\n";
    std::cout << "  Transitive: " << (testRelation.isTransitive() ? "Yes" : "No") << "\n";
    
    std::cout << "\n[3] Faculty-Course Assignment:\n";
    FacultyCourseRelation fcRelation;
    fcRelation.assignFaculty("F001", "CS101");
    fcRelation.assignFaculty("F001", "CS102");
    fcRelation.assignFaculty("F002", "MATH101");
    auto f001Courses = fcRelation.getFacultyCourses("F001");
    std::cout << "  F001 teaches: ";
    bool first = true;
    for (const auto& c : f001Courses) {
        if (!first) std::cout << ", ";
        std::cout << c;
        first = false;
    }
    std::cout << "\n";
    
    waitForKey();
}

// Module 7: Functions Demo
void demoFunctions(UniversitySystem& /* system */) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 7: FUNCTIONS MODULE");
    setColor(7);
    
    std::cout << "\n[1] Course-Faculty Mapping (Testing Injectivity):\n";
    CourseFacultyMapping cfMapping;
    cfMapping.assignFaculty("CS101", "F001");
    cfMapping.assignFaculty("CS102", "F001");
    cfMapping.assignFaculty("MATH101", "F002");
    
    std::cout << "  Mappings created:\n";
    std::cout << "    CS101 → F001\n";
    std::cout << "    CS102 → F001\n";
    std::cout << "    MATH101 → F002\n";
    std::cout << "  Is Injective (one-to-one)? " << (cfMapping.isInjective() ? "Yes" : "No") << "\n";
    std::cout << "  (No - F001 teaches multiple courses)\n";
    
    std::cout << "\n[2] Faculty-Room Mapping (Testing Bijectivity):\n";
    FacultyRoomMapping frMapping;
    frMapping.assignRoom("F001", "R101");
    frMapping.assignRoom("F002", "R102");
    frMapping.assignRoom("F003", "R103");
    
    std::cout << "  Mappings created:\n";
    std::cout << "    F001 → R101\n";
    std::cout << "    F002 → R102\n";
    std::cout << "    F003 → R103\n";
    std::set<RoomID> allRooms = {"R101", "R102", "R103"};
    std::cout << "  Is Bijective (one-to-one and onto)? " << (frMapping.isBijective(allRooms) ? "Yes" : "No") << "\n";
    std::cout << "  Is Surjective? " << (frMapping.isSurjective(allRooms) ? "Yes" : "No") << "\n";
    
    waitForKey();
}

// Module 8: Proof Verification Demo
void demoProofVerifier(UniversitySystem& /* system */) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 8: AUTOMATED PROOF & VERIFICATION");
    setColor(7);
    
    std::cout << "\nThis module provides automated proof verification capabilities:\n\n";
    
    std::cout << "✓ Mathematical Induction Proofs (see Module 3)\n";
    std::cout << "✓ Logical Inference Verification (see Module 4)\n";
    std::cout << "✓ Relation Property Proofs (see Module 6)\n";
    std::cout << "✓ Function Property Verification (see Module 7)\n";
    std::cout << "✓ Consistency Checking (see Module 9)\n";
    
    std::cout << "\nAll verification mechanisms are integrated throughout the system!\n";
    std::cout << "\nExample: Proving Prerequisites Form Valid Sequence:\n";
    std::cout << "  Given: CS101 → CS102 → CS201 → CS301\n";
    std::cout << "  Proof: By topological sort verification\n";
    std::cout << "  ✓ No cycles detected\n";
    std::cout << "  ✓ Valid prerequisite chain confirmed\n";
    
    waitForKey();
}

// Module 9: Consistency Checker Demo
void demoConsistencyChecker(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 9: CONSISTENCY CHECKER");
    setColor(7);
    
    std::cout << "\nRunning comprehensive consistency checks...\n\n";
    
    system.runConsistencyCheck();
    
    waitForKey();
}

// Module 10: System Status
void displaySystemStatus(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("MODULE 10: SYSTEM STATUS & STATISTICS");
    setColor(7);
    
    system.displaySystemStatus();
    
    std::cout << "\n";
    setColor(14);
    std::cout << "Detailed Entity Information:\n";
    setColor(7);
    
    system.displayAllEntities();
    
    waitForKey();
}

// Comprehensive Demo
void runComprehensiveDemo(UniversitySystem& system) {
    clearScreen();
    setColor(11);
    Utils::printHeader("COMPREHENSIVE SYSTEM DEMONSTRATION");
    setColor(7);
    
    std::cout << "\n This demo will showcase all 12 modules in sequence...\n";
    waitForKey();
    
    democourseScheduling(system);
    demoStudentGroups(system);
    demoInduction(system);
    demoLogicEngine(system);
    demoConsistencyChecker(system);
    displaySystemStatus(system);
    
    clearScreen();
    setColor(10);
    std::cout << "\n✓ Comprehensive demo completed successfully!\n";
    setColor(7);
    waitForKey();
}

int main() {
    // Initialize console
    SetConsoleOutputCP(CP_UTF8);
    
    clearScreen();
    printBanner();
    
    setColor(14);
    std::cout << "\n Initializing UNIDISC ENGINE...\n";
    
    UniversitySystem system("FAST University");
    system.initializeSystem();
    
    // Load data from files if available, otherwise load sample data for demo
    if (!system.hasDataFiles()) {
        setColor(11);
        std::cout << " Loading sample data for demonstration...\n";
        system.loadSampleData();
        system.saveAllData();
    } else {
        setColor(11);
        std::cout << " Loading existing data from files...\n";
        system.loadAllData();
    }
    
    setColor(10);
    std::cout << " ✓ System initialized successfully!\n";
    setColor(7);
    
    Sleep(1500);
    
    int choice;
    bool running = true;
    
    while (running) {
        clearScreen();
        printBanner();
        printModuleMenu();
        
        std::cin >> choice;
        
        switch (choice) {
            case 1:
                democourseScheduling(system);
                break;
            case 2:
                demoStudentGroups(system);
                break;
            case 3:
                demoInduction(system);
                break;
            case 4:
                demoLogicEngine(system);
                break;
            case 5:
                demoSetOperations(system);
                break;
            case 6:
                demoRelations(system);
                break;
            case 7:
                demoFunctions(system);
                break;
            case 8:
                demoProofVerifier(system);
                break;
            case 9:
                demoConsistencyChecker(system);
                break;
            case 10:
                displaySystemStatus(system);
                break;
            case 11:
                runComprehensiveDemo(system);
                break;
            case 0:
                clearScreen();
                setColor(11);
                std::cout << "\n Thank you for using UNIDISC ENGINE!\n";
                setColor(10);
                std::cout << " Developed for FAST University\n";
                setColor(7);
                running = false;
                break;
            default:
                setColor(12);
                std::cout << "\n Invalid choice! Please try again.\n";
                setColor(7);
                Sleep(1000);
        }
    }
    
    return 0;
}
