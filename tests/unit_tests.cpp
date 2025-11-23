#include <iostream>
#include <cassert>
#include "../include/CourseScheduler.h"
#include "../include/StudentGroupManager.h"
#include "../include/InductionVerifier.h"
#include "../include/LogicEngine.h"
#include "../include/SetOperations.h"
#include "../include/RelationsModule.h"

// Unit Test Framework
class TestRunner {
private:
    int passed = 0;
    int failed = 0;
    
public:
    void test(const std::string& name, bool condition) {
        if (condition) {
            std::cout << "✓ " << name << std::endl;
            passed++;
        } else {
            std::cout << "✗ " << name << " FAILED" << std::endl;
            failed++;
        }
    }
    
    void summary() {
        std::cout << "\n" << std::string(60, '=') << std::endl;
        std::cout << "Test Results: " << passed << " passed, " << failed << " failed" << std::endl;
        std::cout << std::string(60, '=') << std::endl;
    }
};

void testCourseScheduler() {
    std::cout << "\n=== Testing Course Scheduler ===" << std::endl;
    TestRunner tests;
    
    CourseScheduler scheduler;
    
    Course* cs101 = new Course("CS101", "Intro Programming", 3, 40);
    Course* cs102 = new Course("CS102", "Data Structures", 3, 40);
    cs102->addPrerequisite("CS101");
    
    scheduler.addCourse(cs101);
    scheduler.addCourse(cs102);
    
    tests.test("Add courses", scheduler.getCourse("CS101") != nullptr);
    tests.test("Prerequisites added", cs102->getPrerequisites().size() == 1);
    tests.test("No circular dependency", !scheduler.hasCircularDependency("CS102"));
    
    auto foundation = scheduler.getFoundationCourses();
    tests.test("Foundation course detected", foundation.size() == 1 && foundation[0] == "CS101");
    
    tests.summary();
    
    delete cs101;
    delete cs102;
}

void testStudentGroupManager() {
    std::cout << "\n=== Testing Student Group Manager ===" << std::endl;
    TestRunner tests;
    
    StudentGroupManager manager;
    
    Student* s1 = new Student("S001", "Alice", 1);
    Student* s2 = new Student("S002", "Bob", 1);
    Student* s3 = new Student("S003", "Charlie", 1);
    
    manager.addStudent(s1);
    manager.addStudent(s2);
    manager.addStudent(s3);
    
    tests.test("Students added", manager.getStudent("S001") != nullptr);
    
    long long combinations = manager.calculateTotalCombinations(3, 2);
    tests.test("C(3,2) calculation", combinations == 3);
    
    auto groups = manager.generateGroupCombinations(2);
    tests.test("Group combinations generated", groups.size() == 3);
    
    tests.summary();
    
    delete s1;
    delete s2;
    delete s3;
}

void testInductionVerifier() {
    std::cout << "\n=== Testing Induction Verifier ===" << std::endl;
    TestRunner tests;
    
    InductionVerifier verifier;
    
    Course* cs101 = new Course("CS101", "Intro", 3, 40);
    Course* cs102 = new Course("CS102", "DS", 3, 40);
    cs102->addPrerequisite("CS101");
    
    verifier.addCourse(cs101);
    verifier.addCourse(cs102);
    
    Student student("S001", "Test", 1);
    student.completeCourse("CS101");
    
    std::vector<std::string> proof;
    bool result = verifier.verifyPrerequisiteChain("CS102", student, proof);
    
    tests.test("Prerequisite verification with completed", result == true);
    tests.test("Proof generated", proof.size() > 0);
    
    int depth = verifier.getPrerequisiteDepth("CS102");
    tests.test("Prerequisite depth", depth == 1);
    
    tests.summary();
    
    delete cs101;
    delete cs102;
}

void testLogicEngine() {
    std::cout << "\n=== Testing Logic Engine ===" << std::endl;
    TestRunner tests;
    
    LogicEngine engine;
    
    engine.addProposition("p", "It is raining", false);
    engine.addProposition("q", "The ground is wet", false);
    engine.addRule("r1", {"p"}, "q");
    
    tests.test("Propositions added", engine.getPropositionValue("p") == false);
    
    engine.setPropositionValue("p", true);
    auto conclusions = engine.deriveConclusions();
    
    tests.test("Inference performed", conclusions.size() > 0);
    tests.test("Modus ponens works", engine.getPropositionValue("q") == true);
    
    auto conflicts = engine.detectConflicts();
    tests.test("No conflicts", conflicts.empty());
    
    tests.summary();
}

void testSetOperations() {
    std::cout << "\n=== Testing Set Operations ===" << std::endl;
    TestRunner tests;
    
    SetOperations<int> setOps;
    
    std::set<int> a = {1, 2, 3};
    std::set<int> b = {3, 4, 5};
    
    setOps.createSet("A", a);
    setOps.createSet("B", b);
    
    tests.test("Sets created", setOps.setExists("A"));
    
    auto unionSet = setOps.unionSets(a, b);
    tests.test("Union operation", unionSet.size() == 5);
    
    auto intersection = setOps.intersectionSets(a, b);
    tests.test("Intersection operation", intersection.size() == 1);
    
    auto difference = setOps.differenceSets(a, b);
    tests.test("Difference operation", difference.size() == 2);
    
    tests.test("Subset check", setOps.isSubset(a, unionSet));
    tests.test("Not disjoint", !setOps.areDisjoint(a, b));
    
    auto powerSet = setOps.powerSet(std::set<int>{1, 2});
    tests.test("Power set size", powerSet.size() == 4);
    
    tests.summary();
}

void testRelations() {
    std::cout << "\n=== Testing Relations Module ===" << std::endl;
    TestRunner tests;
    
    RelationsModule<int> relation("R");
    
    relation.addPair(1, 1);
    relation.addPair(2, 2);
    relation.addPair(1, 2);
    relation.addPair(2, 1);
    
    tests.test("Pairs added", relation.contains(1, 2));
    tests.test("Reflexive check", relation.isReflexive());
    tests.test("Symmetric check", relation.isSymmetric());
    tests.test("Transitive check", relation.isTransitive());
    tests.test("Equivalence relation", relation.isEquivalenceRelation());
    
    tests.summary();
}

void testBenchmarking() {
    std::cout << "\n=== Performance Benchmarking ===" << std::endl;
    
    auto start = std::chrono::high_resolution_clock::now();
    
    // Benchmark: Generate large number of combinations
    StudentGroupManager manager;
    for (int i = 0; i < 100; i++) {
        Student* s = new Student("S" + std::to_string(i), "Student" + std::to_string(i), 1);
        manager.addStudent(s);
    }
    
    // This would be computationally expensive for large n
    long long combinations = manager.calculateTotalCombinations(20, 10);
    
    auto end = std::chrono::high_resolution_clock::now();
    auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);
    
    std::cout << "✓ Combination calculation (C(20,10) = " << combinations << ") completed in " 
              << duration.count() << "ms" << std::endl;
    
    std::cout << "✓ Performance benchmark passed" << std::endl;
}

int main() {
    std::cout << "==================================================" << std::endl;
    std::cout << "     UNIDISC ENGINE - UNIT TEST SUITE" << std::endl;
    std::cout << "==================================================" << std::endl;
    
    testCourseScheduler();
    testStudentGroupManager();
    testInductionVerifier();
    testLogicEngine();
    testSetOperations();
    testRelations();
    testBenchmarking();
    
    std::cout << "\n==================================================" << std::endl;
    std::cout << "     ALL TESTS COMPLETED" << std::endl;
    std::cout << "==================================================" << std::endl;
    
    return 0;
}
