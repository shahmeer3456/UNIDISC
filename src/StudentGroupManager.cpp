#include "../include/StudentGroupManager.h"

void StudentGroupManager::addStudent(Student* student) {
    if (student) {
        students.push_back(student);
    }
}

Student* StudentGroupManager::getStudent(const StudentID& id) {
    for (auto* student : students) {
        if (student && student->getID() == id) {
            return student;
        }
    }
    return nullptr;
}

void StudentGroupManager::generateCombinationsHelper(
    const std::vector<StudentID>& elements,
    int start,
    int k,
    std::vector<StudentID>& current,
    std::vector<std::vector<StudentID>>& result
) {
    if (static_cast<int>(current.size()) == k) {
        result.push_back(current);
        return;
    }
    
    for (int i = start; i < static_cast<int>(elements.size()); ++i) {
        current.push_back(elements[i]);
        generateCombinationsHelper(elements, i + 1, k, current, result);
        current.pop_back();
    }
}

long long StudentGroupManager::factorial(int n) {
    if (n <= 1) return 1;
    
    if (factorialCache.find(n) != factorialCache.end()) {
        return factorialCache[n];
    }
    
    long long result = n * factorial(n - 1);
    factorialCache[n] = result;
    return result;
}

long long StudentGroupManager::binomialCoefficient(int n, int k) {
    if (k > n || k < 0) return 0;
    if (k == 0 || k == n) return 1;
    
    // Use symmetry property: C(n,k) = C(n, n-k)
    if (k > n - k) {
        k = n - k;
    }
    
    return factorial(n) / (factorial(k) * factorial(n - k));
}

std::vector<std::vector<StudentID>> StudentGroupManager::generateGroupCombinations(int groupSize) {
    std::vector<StudentID> studentIds;
    for (const auto* student : students) {
        if (student) {
            studentIds.push_back(student->getID());
        }
    }
    
    return generateCombinations(studentIds, groupSize);
}

std::vector<std::vector<StudentID>> StudentGroupManager::generateCombinations(
    const std::vector<StudentID>& studentIds,
    int groupSize
) {
    std::vector<std::vector<StudentID>> result;
    std::vector<StudentID> current;
    
    generateCombinationsHelper(studentIds, 0, groupSize, current, result);
    
    return result;
}

std::vector<std::vector<StudentID>> StudentGroupManager::assignProjectGroups(
    int groupSize,
    const std::string& assignmentName
) {
    auto combinations = generateGroupCombinations(groupSize);
    
    // Simple greedy assignment: pick non-overlapping groups
    std::vector<std::vector<StudentID>> assignment;
    std::set<StudentID> assigned;
    
    for (const auto& group : combinations) {
        bool canAssign = true;
        for (const auto& studentId : group) {
            if (assigned.find(studentId) != assigned.end()) {
                canAssign = false;
                break;
            }
        }
        
        if (canAssign) {
            assignment.push_back(group);
            for (const auto& studentId : group) {
                assigned.insert(studentId);
            }
        }
    }
    
    groupAssignments[assignmentName] = assignment;
    return assignment;
}

std::map<int, std::vector<StudentID>> StudentGroupManager::assignLabSessions(
    int sessionsCount,
    int maxPerSession
) {
    std::map<int, std::vector<StudentID>> sessions;
    
    int currentSession = 0;
    for (const auto* student : students) {
        if (!student) continue;
        
        if (static_cast<int>(sessions[currentSession].size()) >= maxPerSession) {
            currentSession++;
            if (currentSession >= sessionsCount) {
                currentSession = 0;
            }
        }
        
        sessions[currentSession].push_back(student->getID());
    }
    
    return sessions;
}

long long StudentGroupManager::calculateTotalCombinations(int n, int k) {
    return binomialCoefficient(n, k);
}

std::vector<StudentID> StudentGroupManager::getStudentsInCourse(const CourseID& courseId) {
    std::vector<StudentID> result;
    
    for (const auto* student : students) {
        if (student && student->isEnrolled(courseId)) {
            result.push_back(student->getID());
        }
    }
    
    return result;
}

void StudentGroupManager::displayAllStudents() const {
    Utils::printHeader("ALL STUDENTS");
    for (const auto* student : students) {
        if (student) {
            student->display();
            std::cout << std::endl;
        }
    }
}

void StudentGroupManager::displayGroupAssignments(const std::string& assignmentName) const {
    auto it = groupAssignments.find(assignmentName);
    if (it == groupAssignments.end()) {
        std::cout << "No assignment found: " << assignmentName << std::endl;
        return;
    }
    
    Utils::printHeader("GROUP ASSIGNMENT: " + assignmentName);
    int groupNum = 1;
    for (const auto& group : it->second) {
        std::cout << "Group " << groupNum++ << ": ";
        for (const auto& studentId : group) {
            std::cout << studentId << " ";
        }
        std::cout << std::endl;
    }
}
