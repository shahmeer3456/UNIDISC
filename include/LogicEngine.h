#ifndef LOGIC_ENGINE_H
#define LOGIC_ENGINE_H

#include "Common.h"

// Module 4: Logic & Inference Engine (25 marks)
class LogicEngine {
private:
    // Propositional logic structures
    struct Proposition {
        std::string id;
        std::string statement;
        bool value;
        
        Proposition() : id(""), statement(""), value(false) {}
        Proposition(const std::string& i, const std::string& s, bool v = false)
            : id(i), statement(s), value(v) {}
    };
    
    struct Rule {
        std::string id;
        std::vector<std::string> premises; // Proposition IDs
        std::string conclusion; // Proposition ID
        std::string ruleType; // "modus_ponens", "modus_tollens", "hypothetical_syllogism", etc.
        
        Rule(const std::string& i, const std::vector<std::string>& p, 
             const std::string& c, const std::string& rt = "implication")
            : id(i), premises(p), conclusion(c), ruleType(rt) {}
    };
    
    std::map<std::string, Proposition> propositions;
    std::vector<Rule> rules;
    std::vector<std::string> inferenceLog;
    
    // Inference rules
    bool modusPonens(const Rule& rule);
    bool modusTollens(const Rule& rule);
    bool hypotheticalSyllogism(const Rule& rule);
    bool disjunctiveSyllogism(const Rule& rule);
    
    // Parse logical expressions
    bool evaluateExpression(const std::string& expr);
    
public:
    LogicEngine() = default;
    
    // Proposition management
    void addProposition(const std::string& id, const std::string& statement, bool value = false);
    void setPropositionValue(const std::string& id, bool value);
    bool getPropositionValue(const std::string& id) const;
    
    // Rule management
    void addRule(const std::string& id, const std::vector<std::string>& premises,
                 const std::string& conclusion, const std::string& ruleType = "implication");
    
    // Parse and add rules from string
    // Format: "IF prof_x_teaches_cs101 THEN lab_must_be_a"
    void parseAndAddRule(const std::string& ruleString);
    
    // Inference engine
    bool performInference();
    std::vector<std::string> deriveConclusions();
    
    // Conflict detection
    std::vector<std::string> detectConflicts();
    
    // Verify specific rule
    bool verifyRule(const std::string& ruleId);
    
    // Check if conclusion can be derived
    bool canDerive(const std::string& propositionId);
    
    // Tautology checking
    bool isTautology(const std::string& expression);
    
    // Generate truth table
    std::vector<std::map<std::string, bool>> generateTruthTable(
        const std::vector<std::string>& propositionIds
    );
    
    // Display
    void displayPropositions() const;
    void displayRules() const;
    void displayInferenceLog() const;
    
    // Clear inference log
    void clearInferenceLog() { inferenceLog.clear(); }
};

#endif // LOGIC_ENGINE_H
