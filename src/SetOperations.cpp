#include "../include/SetOperations.h"

// Template specialization implementations

template<typename T>
void SetOperations<T>::createSet(const std::string& name, const std::set<T>& elements) {
    namedSets[name] = elements;
}

template<typename T>
std::set<T> SetOperations<T>::getSet(const std::string& name) const {
    auto it = namedSets.find(name);
    return (it != namedSets.end()) ? it->second : std::set<T>();
}

template<typename T>
bool SetOperations<T>::setExists(const std::string& name) const {
    return namedSets.find(name) != namedSets.end();
}

template<typename T>
void SetOperations<T>::removeSet(const std::string& name) {
    namedSets.erase(name);
}

template<typename T>
std::set<T> SetOperations<T>::unionSets(const std::set<T>& a, const std::set<T>& b) const {
    std::set<T> result = a;
    result.insert(b.begin(), b.end());
    return result;
}

template<typename T>
std::set<T> SetOperations<T>::intersectionSets(const std::set<T>& a, const std::set<T>& b) const {
    std::set<T> result;
    std::set_intersection(a.begin(), a.end(), b.begin(), b.end(),
                         std::inserter(result, result.begin()));
    return result;
}

template<typename T>
std::set<T> SetOperations<T>::differenceSets(const std::set<T>& a, const std::set<T>& b) const {
    std::set<T> result;
    std::set_difference(a.begin(), a.end(), b.begin(), b.end(),
                       std::inserter(result, result.begin()));
    return result;
}

template<typename T>
std::set<T> SetOperations<T>::symmetricDifference(const std::set<T>& a, const std::set<T>& b) const {
    std::set<T> result;
    std::set_symmetric_difference(a.begin(), a.end(), b.begin(), b.end(),
                                 std::inserter(result, result.begin()));
    return result;
}

template<typename T>
std::set<T> SetOperations<T>::unionSets(const std::string& nameA, const std::string& nameB) {
    return unionSets(getSet(nameA), getSet(nameB));
}

template<typename T>
std::set<T> SetOperations<T>::intersectionSets(const std::string& nameA, const std::string& nameB) {
    return intersectionSets(getSet(nameA), getSet(nameB));
}

template<typename T>
std::set<T> SetOperations<T>::differenceSets(const std::string& nameA, const std::string& nameB) {
    return differenceSets(getSet(nameA), getSet(nameB));
}

template<typename T>
bool SetOperations<T>::isSubset(const std::set<T>& a, const std::set<T>& b) const {
    return std::includes(b.begin(), b.end(), a.begin(), a.end());
}

template<typename T>
bool SetOperations<T>::isSuperset(const std::set<T>& a, const std::set<T>& b) const {
    return isSubset(b, a);
}

template<typename T>
bool SetOperations<T>::isProperSubset(const std::set<T>& a, const std::set<T>& b) const {
    return isSubset(a, b) && a.size() < b.size();
}

template<typename T>
bool SetOperations<T>::areDisjoint(const std::set<T>& a, const std::set<T>& b) const {
    return intersectionSets(a, b).empty();
}

template<typename T>
bool SetOperations<T>::areEqual(const std::set<T>& a, const std::set<T>& b) const {
    return a == b;
}

template<typename T>
std::vector<std::set<T>> SetOperations<T>::powerSet(const std::set<T>& s) {
    std::vector<T> elements(s.begin(), s.end());
    std::vector<std::set<T>> result;
    std::set<T> current;
    
    generatePowerSetHelper(elements, 0, current, result);
    
    return result;
}

template<typename T>
std::set<std::pair<T, T>> SetOperations<T>::cartesianProduct(const std::set<T>& a, const std::set<T>& b) const {
    std::set<std::pair<T, T>> result;
    
    for (const auto& elemA : a) {
        for (const auto& elemB : b) {
            result.insert({elemA, elemB});
        }
    }
    
    return result;
}

template<typename T>
void SetOperations<T>::displaySet(const std::set<T>& s, const std::string& name) const {
    if (!name.empty()) {
        std::cout << name << " = ";
    }
    std::cout << "{ ";
    bool first = true;
    for (const auto& elem : s) {
        if (!first) std::cout << ", ";
        std::cout << elem;
        first = false;
    }
    std::cout << " }" << std::endl;
}

template<typename T>
void SetOperations<T>::displayAllSets() const {
    for (const auto& [name, set] : namedSets) {
        displaySet(set, name);
    }
}

// Explicit template instantiations
template class SetOperations<std::string>;
template class SetOperations<int>;
