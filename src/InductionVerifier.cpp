#include "../include/InductionVerifier.h"

void InductionVerifier::addCourse(Course* course) {
    if (course) {
        courses[course->getID()] = course;
    }
}

bool InductionVerifier::verifyBaseCase(
    const CourseID& courseId,
    const std::set<CourseID>& completed
) {
    auto it = courses.find(courseId);
    if (it == courses.end()) return false;
    
    const auto& prereqs = it->second->getPrerequisites();
    
    if (prereqs.empty()) {
        return true; // Base case: course has no prerequisites
    }
    
    // Check if all direct prerequisites are completed
    for (const auto& prereq : prereqs) {
        if (completed.find(prereq) == completed.end()) {
            return false;
        }
    }
    
    return true;
}

bool InductionVerifier::verifyInductiveStep(
    const CourseID& courseId,
    const std::set<CourseID>& completed
) {
    auto it = courses.find(courseId);
    if (it == courses.end()) return false;
    
    const auto& prereqs = it->second->getPrerequisites();
    
    // Inductive hypothesis: assume all prerequisites can be taken
    // Inductive step: verify current course can be taken given prerequisites
    for (const auto& prereq : prereqs) {
        if (completed.find(prereq) == completed.end()) {
            return false;
        }
    }
    
    return true;
}

bool InductionVerifier::verifyPrerequisiteChainHelper(
    const CourseID& courseId,
    const std::set<CourseID>& completed,
    std::set<CourseID>& visited,
    int depth,
    std::vector<std::string>& proof
) {
    if (visited.find(courseId) != visited.end()) {
        proof.push_back("  [Cycle detected at " + courseId + "]");
        return false;
    }
    
    auto it = courses.find(courseId);
    if (it == courses.end()) {
        proof.push_back("  [Course " + courseId + " not found]");
        return false;
    }
    
    visited.insert(courseId);
    Course* course = it->second;
    const auto& prereqs = course->getPrerequisites();
    
    // Base case
    if (prereqs.empty()) {
        proof.push_back("  Base Case: " + courseId + " has no prerequisites ✓");
        visited.erase(courseId);
        return true;
    }
    
    // Inductive step
    std::string indent(depth * 2, ' ');
    proof.push_back(indent + "Checking " + courseId + ":");
    
    bool allSatisfied = true;
    for (const auto& prereq : prereqs) {
        if (completed.find(prereq) != completed.end()) {
            proof.push_back(indent + "  ✓ " + prereq + " is completed");
        } else {
            proof.push_back(indent + "  ✗ " + prereq + " is NOT completed");
            allSatisfied = false;
        }
    }
    
    visited.erase(courseId);
    return allSatisfied;
}

bool InductionVerifier::verifyPrerequisiteChain(
    const CourseID& targetCourse,
    const Student& student,
    std::vector<std::string>& proof
) {
    proof.clear();
    proof.push_back("=== Mathematical Induction Proof ===");
    proof.push_back("Target Course: " + targetCourse);
    proof.push_back("Student: " + student.getName());
    proof.push_back("");
    
    const auto& completed = student.getCompletedCourses();
    std::set<CourseID> visited;
    
    return verifyPrerequisiteChainHelper(targetCourse, completed, visited, 0, proof);
}

bool InductionVerifier::strongInductionHelper(
    const CourseID& courseId,
    const std::set<CourseID>& completed,
    std::map<CourseID, bool>& verified,
    int depth,
    std::vector<std::string>& proof
) {
    // Check if already verified
    if (verified.find(courseId) != verified.end()) {
        return verified[courseId];
    }
    
    auto it = courses.find(courseId);
    if (it == courses.end()) {
        verified[courseId] = false;
        return false;
    }
    
    Course* course = it->second;
    const auto& prereqs = course->getPrerequisites();
    
    std::string indent(depth * 2, ' ');
    
    // Base case: no prerequisites
    if (prereqs.empty()) {
        proof.push_back(indent + "Base: " + courseId + " (no prerequisites) ✓");
        verified[courseId] = true;
        return true;
    }
    
    // Strong induction: verify ALL prerequisites recursively
    proof.push_back(indent + "Strong Induction Step for " + courseId + ":");
    bool allVerified = true;
    
    for (const auto& prereq : prereqs) {
        // Check if prerequisite is completed
        if (completed.find(prereq) == completed.end()) {
            proof.push_back(indent + "  ✗ " + prereq + " not completed");
            allVerified = false;
            continue;
        }
        
        // Recursively verify the prerequisite's prerequisites
        if (!strongInductionHelper(prereq, completed, verified, depth + 1, proof)) {
            proof.push_back(indent + "  ✗ " + prereq + " verification failed");
            allVerified = false;
        } else {
            proof.push_back(indent + "  ✓ " + prereq + " verified");
        }
    }
    
    verified[courseId] = allVerified;
    return allVerified;
}

bool InductionVerifier::verifyStrongInduction(
    const CourseID& targetCourse,
    const Student& student,
    std::vector<std::string>& proof
) {
    proof.clear();
    proof.push_back("=== Strong Induction Proof ===");
    proof.push_back("Target Course: " + targetCourse);
    proof.push_back("Student: " + student.getName());
    proof.push_back("");
    proof.push_back("Verifying all direct and indirect prerequisites...");
    proof.push_back("");
    
    const auto& completed = student.getCompletedCourses();
    std::map<CourseID, bool> verified;
    
    return strongInductionHelper(targetCourse, completed, verified, 0, proof);
}

std::vector<std::string> InductionVerifier::generateFormalProof(
    const CourseID& targetCourse,
    const Student& student,
    bool useStrongInduction
) {
    std::vector<std::string> proof;
    
    if (useStrongInduction) {
        verifyStrongInduction(targetCourse, student, proof);
    } else {
        verifyPrerequisiteChain(targetCourse, student, proof);
    }
    
    return proof;
}

bool InductionVerifier::verifyAllIndirectPrerequisites(
    const CourseID& courseId,
    const std::set<CourseID>& completed
) {
    std::map<CourseID, bool> verified;
    std::vector<std::string> proof;
    
    return strongInductionHelper(courseId, completed, verified, 0, proof);
}

int InductionVerifier::getPrerequisiteDepth(const CourseID& courseId) {
    auto it = courses.find(courseId);
    if (it == courses.end()) return -1;
    
    const auto& prereqs = it->second->getPrerequisites();
    if (prereqs.empty()) return 0;
    
    int maxDepth = 0;
    for (const auto& prereq : prereqs) {
        int depth = getPrerequisiteDepth(prereq);
        maxDepth = std::max(maxDepth, depth + 1);
    }
    
    return maxDepth;
}

void InductionVerifier::displayProofSteps(const std::vector<std::string>& proof) const {
    Utils::printHeader("PROOF");
    for (const auto& step : proof) {
        std::cout << step << std::endl;
    }
    Utils::printLine('-', 80);
}
