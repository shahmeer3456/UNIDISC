#ifndef PROOF_VERIFIER_H
#define PROOF_VERIFIER_H

#include "Common.h"
#include "CourseScheduler.h"
#include "LogicEngine.h"
#include "RelationsModule.h"

// Module 8: Automated Proof & Verification Module (15 marks)
class ProofVerifier {
private:
    struct ProofStep {
        int stepNumber;
        std::string statement;
        std::string justification;
        bool verified;
        
        ProofStep(int num, const std::string& stmt, const std::string& just, bool v = true)
            : stepNumber(num), statement(stmt), justification(just), verified(v) {}
    };
    
    std::vector<ProofStep> currentProof;
    std::map<std::string, std::vector<ProofStep>> savedProofs;
    
    // Helper methods
    std::string generatePrerequisiteProof(
        const CourseID& course,
        const std::set<CourseID>& completed,
        CourseScheduler* scheduler
    );
    
    std::string generateCourseChainProof(
        const std::vector<CourseID>& chain,
        CourseScheduler* scheduler
    );
    
public:
    ProofVerifier() = default;
    
    // Proof generation
    std::vector<ProofStep> generatePrerequisiteProof(
        const CourseID& targetCourse,
        const Student& student,
        CourseScheduler* scheduler
    );
    
    std::vector<ProofStep> generateLogicProof(
        const std::string& conclusion,
        const std::vector<std::string>& premises,
        LogicEngine* engine
    );
    
    std::vector<ProofStep> generateRelationProof(
        const std::string& property,
        RelationsModule<std::string>* relation
    );
    
    // Direct proof
    std::vector<ProofStep> directProof(
        const std::string& hypothesis,
        const std::string& conclusion
    );
    
    // Proof by contradiction
    std::vector<ProofStep> proofByContradiction(
        const std::string& statement
    );
    
    // Proof by induction
    std::vector<ProofStep> proofByInduction(
        const std::string& baseCase,
        const std::string& inductiveStep,
        int n
    );
    
    // Verify proof steps
    bool verifyProof(const std::vector<ProofStep>& proof);
    
    // Save and load proofs
    void saveProof(const std::string& name, const std::vector<ProofStep>& proof);
    std::vector<ProofStep> loadProof(const std::string& name);
    
    // Display proofs
    void displayProof(const std::vector<ProofStep>& proof) const;
    void displayProofFormatted(const std::vector<ProofStep>& proof) const;
    
    // Export proof
    std::string exportProofToLatex(const std::vector<ProofStep>& proof) const;
    std::string exportProofToText(const std::vector<ProofStep>& proof) const;
};

#endif // PROOF_VERIFIER_H
