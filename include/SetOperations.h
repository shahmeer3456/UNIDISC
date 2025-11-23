#ifndef SET_OPERATIONS_H
#define SET_OPERATIONS_H

#include "Common.h"

// Module 5: Set Operations Module (15 marks)
template<typename T>
class SetOperations {
private:
    std::map<std::string, std::set<T>> namedSets;
    
    // Helper for power set generation
    void generatePowerSetHelper(
        const std::vector<T>& elements,
        int index,
        std::set<T>& current,
        std::vector<std::set<T>>& result
    ) {
        if (index == static_cast<int>(elements.size())) {
            result.push_back(current);
            return;
        }
        
        // Don't include current element
        generatePowerSetHelper(elements, index + 1, current, result);
        
        // Include current element
        current.insert(elements[index]);
        generatePowerSetHelper(elements, index + 1, current, result);
        current.erase(elements[index]);
    }
    
public:
    SetOperations() = default;
    
    // Set management
    void createSet(const std::string& name, const std::set<T>& elements);
    std::set<T> getSet(const std::string& name) const;
    bool setExists(const std::string& name) const;
    void removeSet(const std::string& name);
    
    // Basic set operations
    std::set<T> unionSets(const std::set<T>& a, const std::set<T>& b) const;
    std::set<T> intersectionSets(const std::set<T>& a, const std::set<T>& b) const;
    std::set<T> differenceSets(const std::set<T>& a, const std::set<T>& b) const;
    std::set<T> symmetricDifference(const std::set<T>& a, const std::set<T>& b) const;
    
    // Named set operations
    std::set<T> unionSets(const std::string& nameA, const std::string& nameB);
    std::set<T> intersectionSets(const std::string& nameA, const std::string& nameB);
    std::set<T> differenceSets(const std::string& nameA, const std::string& nameB);
    
    // Set properties
    bool isSubset(const std::set<T>& a, const std::set<T>& b) const;
    bool isSuperset(const std::set<T>& a, const std::set<T>& b) const;
    bool isProperSubset(const std::set<T>& a, const std::set<T>& b) const;
    bool areDisjoint(const std::set<T>& a, const std::set<T>& b) const;
    bool areEqual(const std::set<T>& a, const std::set<T>& b) const;
    
    // Power set
    std::vector<std::set<T>> powerSet(const std::set<T>& s);
    
    // Cartesian product
    std::set<std::pair<T, T>> cartesianProduct(const std::set<T>& a, const std::set<T>& b) const;
    
    // Cardinality
    size_t cardinality(const std::set<T>& s) const { return s.size(); }
    size_t powerSetCardinality(const std::set<T>& s) const { 
        return static_cast<size_t>(std::pow(2, s.size())); 
    }
    
    // Display
    void displaySet(const std::set<T>& s, const std::string& name = "") const;
    void displayAllSets() const;
};

// Specialization for common university entities
using StudentSet = SetOperations<StudentID>;
using CourseSet = SetOperations<CourseID>;
using FacultySet = SetOperations<FacultyID>;
using RoomSet = SetOperations<RoomID>;

#endif // SET_OPERATIONS_H
