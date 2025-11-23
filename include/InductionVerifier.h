#ifndef INDUCTION_VERIFIER_H
#define INDUCTION_VERIFIER_H

#include "Common.h"
#include "Course.h"
#include "Student.h"

// Module 3: Induction & Strong Induction Module (20 marks)
class InductionVerifier {
private:
    std::map<CourseID, Course*> courses;
    
    // Proof step structure
    struct ProofStep {
        std::string description;
        std::string type; // "base", "hypothesis", "inductive", "conclusion"
        bool verified;
        
        ProofStep(const std::string& desc, const std::string& t, bool v = true)
            : description(desc), type(t), verified(v) {}
    };
    
    std::vector<ProofStep> proofSteps;
    
    // Helper for recursive verification
    bool verifyPrerequisiteChainHelper(
        const CourseID& courseId,
        const std::set<CourseID>& completed,
        std::set<CourseID>& visited,
        int depth,
        std::vector<std::string>& proof
    );
    
    // Strong induction helper
    bool strongInductionHelper(
        const CourseID& courseId,
        const std::set<CourseID>& completed,
        std::map<CourseID, bool>& verified,
        int depth,
        std::vector<std::string>& proof
    );
    
public:
    InductionVerifier() = default;
    
    // Course management
    void addCourse(Course* course);
    
    // Mathematical Induction: Verify single-chain prerequisites
    bool verifyPrerequisiteChain(
        const CourseID& targetCourse,
        const Student& student,
        std::vector<std::string>& proof
    );
    
    // Strong Induction: Verify multi-term prerequisite chains
    bool verifyStrongInduction(
        const CourseID& targetCourse,
        const Student& student,
        std::vector<std::string>& proof
    );
    
    // Base case verification
    bool verifyBaseCase(
        const CourseID& courseId,
        const std::set<CourseID>& completed
    );
    
    // Inductive step verification
    bool verifyInductiveStep(
        const CourseID& courseId,
        const std::set<CourseID>& completed
    );
    
    // Generate formal proof
    std::vector<std::string> generateFormalProof(
        const CourseID& targetCourse,
        const Student& student,
        bool useStrongInduction = false
    );
    
    // Verify all indirect prerequisites are satisfied
    bool verifyAllIndirectPrerequisites(
        const CourseID& courseId,
        const std::set<CourseID>& completed
    );
    
    // Get prerequisite depth
    int getPrerequisiteDepth(const CourseID& courseId);
    
    // Display proof steps
    void displayProofSteps(const std::vector<std::string>& proof) const;
};

#endif // INDUCTION_VERIFIER_H
