#include "../include/ConsistencyChecker.h"

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkCourseOverlaps() {
    std::vector<Conflict> conflicts;
    
    if (!students || !courses) return conflicts;
    
    for (const auto& [studentId, student] : *students) {
        const auto& enrolled = student->getEnrolledCourses();
        
        // Check if student is enrolled in too many courses
        if (enrolled.size() > 6) {
            conflicts.push_back(Conflict(
                "Course Overload",
                "Student " + studentId + " enrolled in " + std::to_string(enrolled.size()) + " courses",
                {studentId},
                "Warning"
            ));
        }
    }
    
    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkMissingPrerequisites() {
    std::vector<Conflict> conflicts;
    
    if (!students || !courses) return conflicts;
    
    for (const auto& [studentId, student] : *students) {
        const auto& enrolled = student->getEnrolledCourses();
        const auto& completed = student->getCompletedCourses();
        
        for (const auto& courseId : enrolled) {
            auto courseIt = courses->find(courseId);
            if (courseIt == courses->end()) continue;
            
            Course* course = courseIt->second;
            for (const auto& prereqId : course->getPrerequisites()) {
                if (completed.find(prereqId) == completed.end()) {
                    conflicts.push_back(Conflict(
                        "Missing Prerequisite",
                        "Student " + studentId + " enrolled in " + courseId + 
                        " without completing " + prereqId,
                        {studentId, courseId, prereqId},
                        "Critical"
                    ));
                }
            }
        }
    }
    
    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkStudentOverload() {
    std::vector<Conflict> conflicts;
    
    if (!students || !courses) return conflicts;
    
    for (const auto& [studentId, student] : *students) {
        const auto& enrolled = student->getEnrolledCourses();
        int totalCredits = 0;
        
        for (const auto& courseId : enrolled) {
            auto courseIt = courses->find(courseId);
            if (courseIt != courses->end()) {
                totalCredits += courseIt->second->getCredits();
            }
        }
        
        if (totalCredits > 18) {
            conflicts.push_back(Conflict(
                "Credit Overload",
                "Student " + studentId + " has " + std::to_string(totalCredits) + " credits",
                {studentId},
                "Warning"
            ));
        }
    }
    
    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkFacultyOverload() {
    std::vector<Conflict> conflicts;
    
    if (!faculty) return conflicts;
    
    for (const auto& [facultyId, fac] : *faculty) {
        int courseCount = fac->getAssignedCourses().size();
        
        if (courseCount > fac->getMaxCourseLoad()) {
            conflicts.push_back(Conflict(
                "Faculty Overload",
                "Faculty " + facultyId + " assigned " + std::to_string(courseCount) + " courses",
                {facultyId},
                "Critical"
            ));
        }
    }
    
    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkRoomCapacity() {
    std::vector<Conflict> conflicts;
    
    if (!courses || !rooms) return conflicts;
    
    for (const auto& [courseId, course] : *courses) {
        int enrolled = course->getEnrolledStudents().size();
        
        if (enrolled > course->getCapacity()) {
            conflicts.push_back(Conflict(
                "Room Overcapacity",
                "Course " + courseId + " has " + std::to_string(enrolled) + 
                " students but capacity is " + std::to_string(course->getCapacity()),
                {courseId},
                "Critical"
            ));
        }
    }
    
    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkCircularPrerequisites() {
    std::vector<Conflict> conflicts;
    
    if (!courses) return conflicts;
    
    for (const auto& [courseId, course] : *courses) {
        std::set<CourseID> visited;
        std::set<CourseID> recursionStack;
        
        // Simple DFS to detect cycles
        std::function<bool(const CourseID&)> hasCycle = [&](const CourseID& id) -> bool {
            if (recursionStack.find(id) != recursionStack.end()) {
                return true; // Cycle detected
            }
            
            if (visited.find(id) != visited.end()) {
                return false;
            }
            
            visited.insert(id);
            recursionStack.insert(id);
            
            auto it = courses->find(id);
            if (it != courses->end()) {
                for (const auto& prereq : it->second->getPrerequisites()) {
                    if (hasCycle(prereq)) {
                        return true;
                    }
                }
            }
            
            recursionStack.erase(id);
            return false;
        };
        
        if (hasCycle(courseId)) {
            conflicts.push_back(Conflict(
                "Circular Prerequisite",
                "Circular dependency detected in course " + courseId,
                {courseId},
                "Critical"
            ));
        }
    }
    
    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::runAllChecks() {
    detectedConflicts.clear();
    
    auto courseOverlaps = checkCourseOverlaps();
    auto missingPrereqs = checkMissingPrerequisites();
    auto studentOverload = checkStudentOverload();
    auto facultyOverload = checkFacultyOverload();
    auto roomCapacity = checkRoomCapacity();
    auto circularPrereqs = checkCircularPrerequisites();
    
    detectedConflicts.insert(detectedConflicts.end(), courseOverlaps.begin(), courseOverlaps.end());
    detectedConflicts.insert(detectedConflicts.end(), missingPrereqs.begin(), missingPrereqs.end());
    detectedConflicts.insert(detectedConflicts.end(), studentOverload.begin(), studentOverload.end());
    detectedConflicts.insert(detectedConflicts.end(), facultyOverload.begin(), facultyOverload.end());
    detectedConflicts.insert(detectedConflicts.end(), roomCapacity.begin(), roomCapacity.end());
    detectedConflicts.insert(detectedConflicts.end(), circularPrereqs.begin(), circularPrereqs.end());
    
    return detectedConflicts;
}

void ConsistencyChecker::displayConflicts() const {
    for (const auto& conflict : detectedConflicts) {
        std::cout << "[" << conflict.severity << "] " << conflict.type << ": " 
                  << conflict.description << std::endl;
    }
}

int ConsistencyChecker::getCriticalConflictCount() const {
    int count = 0;
    for (const auto& conflict : detectedConflicts) {
        if (conflict.severity == "Critical") {
            count++;
        }
    }
    return count;
}
