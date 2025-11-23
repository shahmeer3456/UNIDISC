#include "../include/LogicEngine.h"

void LogicEngine::addProposition(const std::string& id, const std::string& statement, bool value) {
    propositions.insert_or_assign(id, Proposition(id, statement, value));
}

void LogicEngine::setPropositionValue(const std::string& id, bool value) {
    auto it = propositions.find(id);
    if (it != propositions.end()) {
        it->second.value = value;
    }
}

bool LogicEngine::getPropositionValue(const std::string& id) const {
    auto it = propositions.find(id);
    return (it != propositions.end()) ? it->second.value : false;
}

void LogicEngine::addRule(const std::string& id, const std::vector<std::string>& premises,
                         const std::string& conclusion, const std::string& ruleType) {
    rules.push_back(Rule(id, premises, conclusion, ruleType));
}

void LogicEngine::parseAndAddRule(const std::string& ruleString) {
    // Simple parser for "IF p THEN q" format
    std::string upperRule = ruleString;
    std::transform(upperRule.begin(), upperRule.end(), upperRule.begin(), ::toupper);
    
    size_t ifPos = upperRule.find("IF");
    size_t thenPos = upperRule.find("THEN");
    
    if (ifPos != std::string::npos && thenPos != std::string::npos) {
        std::string premise = ruleString.substr(ifPos + 2, thenPos - ifPos - 2);
        std::string conclusion = ruleString.substr(thenPos + 4);
        
        premise = Utils::trim(premise);
        conclusion = Utils::trim(conclusion);
        
        // Create proposition IDs from statements
        std::string premiseId = "p_" + std::to_string(propositions.size());
        std::string conclusionId = "q_" + std::to_string(propositions.size());
        
        addProposition(premiseId, premise, false);
        addProposition(conclusionId, conclusion, false);
        addRule("rule_" + std::to_string(rules.size()), {premiseId}, conclusionId);
        
        inferenceLog.push_back("Parsed rule: " + ruleString);
    }
}

bool LogicEngine::modusPonens(const Rule& rule) {
    // Modus Ponens: If (P → Q) and P, then Q
    if (rule.premises.size() != 1) return false;
    
    const std::string& premiseId = rule.premises[0];
    auto premiseIt = propositions.find(premiseId);
    auto conclusionIt = propositions.find(rule.conclusion);
    
    if (premiseIt == propositions.end() || conclusionIt == propositions.end()) {
        return false;
    }
    
    if (premiseIt->second.value) {
        conclusionIt->second.value = true;
        inferenceLog.push_back("Modus Ponens: " + premiseId + " → " + rule.conclusion);
        return true;
    }
    
    return false;
}

bool LogicEngine::modusTollens(const Rule& rule) {
    // Modus Tollens: If (P → Q) and ¬Q, then ¬P
    if (rule.premises.size() != 1) return false;
    
    const std::string& premiseId = rule.premises[0];
    auto premiseIt = propositions.find(premiseId);
    auto conclusionIt = propositions.find(rule.conclusion);
    
    if (premiseIt == propositions.end() || conclusionIt == propositions.end()) {
        return false;
    }
    
    if (!conclusionIt->second.value) {
        premiseIt->second.value = false;
        inferenceLog.push_back("Modus Tollens: ¬" + rule.conclusion + " → ¬" + premiseId);
        return true;
    }
    
    return false;
}

bool LogicEngine::performInference() {
    bool changed = false;
    
    for (const auto& rule : rules) {
        if (rule.ruleType == "modus_ponens" || rule.ruleType == "implication") {
            if (modusPonens(rule)) {
                changed = true;
            }
        } else if (rule.ruleType == "modus_tollens") {
            if (modusTollens(rule)) {
                changed = true;
            }
        }
    }
    
    return changed;
}

std::vector<std::string> LogicEngine::deriveConclusions() {
    std::vector<std::string> conclusions;
    clearInferenceLog();
    
    // Iteratively apply inference rules until no new conclusions
    int iterations = 0;
    const int maxIterations = 100;
    
    while (iterations < maxIterations && performInference()) {
        iterations++;
    }
    
    // Collect all true conclusions
    for (const auto& [id, prop] : propositions) {
        if (prop.value) {
            conclusions.push_back(prop.statement);
        }
    }
    
    return conclusions;
}

std::vector<std::string> LogicEngine::detectConflicts() {
    std::vector<std::string> conflicts;
    
    // Check for contradictions
    for (const auto& rule : rules) {
        if (rule.premises.size() == 1) {
            const std::string& premiseId = rule.premises[0];
            auto premiseIt = propositions.find(premiseId);
            auto conclusionIt = propositions.find(rule.conclusion);
            
            if (premiseIt != propositions.end() && conclusionIt != propositions.end()) {
                // If premise is true but conclusion is explicitly false
                if (premiseIt->second.value && !conclusionIt->second.value) {
                    conflicts.push_back("Conflict in rule " + rule.id + ": " +
                                      premiseIt->second.statement + " → " +
                                      conclusionIt->second.statement);
                }
            }
        }
    }
    
    return conflicts;
}

bool LogicEngine::verifyRule(const std::string& ruleId) {
    for (const auto& rule : rules) {
        if (rule.id == ruleId) {
            return modusPonens(rule);
        }
    }
    return false;
}

bool LogicEngine::canDerive(const std::string& propositionId) {
    deriveConclusions();
    
    auto it = propositions.find(propositionId);
    return (it != propositions.end() && it->second.value);
}

std::vector<std::map<std::string, bool>> LogicEngine::generateTruthTable(
    const std::vector<std::string>& propositionIds
) {
    std::vector<std::map<std::string, bool>> table;
    int n = propositionIds.size();
    int rows = 1 << n; // 2^n rows
    
    for (int i = 0; i < rows; ++i) {
        std::map<std::string, bool> row;
        for (int j = 0; j < n; ++j) {
            row[propositionIds[j]] = (i & (1 << j)) != 0;
        }
        table.push_back(row);
    }
    
    return table;
}

void LogicEngine::displayPropositions() const {
    Utils::printHeader("PROPOSITIONS");
    for (const auto& [id, prop] : propositions) {
        std::cout << id << ": " << prop.statement 
                  << " = " << (prop.value ? "TRUE" : "FALSE") << std::endl;
    }
}

void LogicEngine::displayRules() const {
    Utils::printHeader("RULES");
    for (const auto& rule : rules) {
        std::cout << rule.id << ": ";
        for (size_t i = 0; i < rule.premises.size(); ++i) {
            std::cout << rule.premises[i];
            if (i < rule.premises.size() - 1) std::cout << " ∧ ";
        }
        std::cout << " → " << rule.conclusion;
        std::cout << " (" << rule.ruleType << ")" << std::endl;
    }
}

void LogicEngine::displayInferenceLog() const {
    Utils::printHeader("INFERENCE LOG");
    for (const auto& entry : inferenceLog) {
        std::cout << "• " << entry << std::endl;
    }
}
