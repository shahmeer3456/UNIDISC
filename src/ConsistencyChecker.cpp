#include "../include/ConsistencyChecker.h"
#include <unordered_map>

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

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkUnassignedCourses() {
    std::vector<Conflict> conflicts;

    if (!courses || !faculty) return conflicts;

    for (const auto& [courseId, course] : *courses) {
        bool assigned = false;
        for (const auto& [facultyId, fac] : *faculty) {
            if (fac->getAssignedCourses().count(courseId)) {
                assigned = true;
                break;
            }
        }

        if (!assigned) {
            conflicts.push_back(Conflict(
                "Unassigned Course",
                "Course " + courseId + " has no faculty assigned",
                std::vector<std::string>{courseId},
                "Warning"
            ));
        }
    }

    return conflicts;
}

std::vector<ConsistencyChecker::Conflict> ConsistencyChecker::checkDoubleBooking() {
    std::vector<Conflict> conflicts;

    if (!rooms) return conflicts;

    std::unordered_map<CourseID, RoomID> courseRoomMap;

    for (const auto& [roomId, room] : *rooms) {
        for (const auto& courseId : room->getScheduledCourses()) {
            auto it = courseRoomMap.find(courseId);
            if (it != courseRoomMap.end() && it->second != roomId) {
                conflicts.push_back(Conflict(
                    "Room Double Booking",
                    "Course " + courseId + " scheduled in rooms " + it->second + " and " + roomId,
                    std::vector<std::string>{courseId, it->second, roomId},
                    "Critical"
                ));
            } else {
                courseRoomMap[courseId] = roomId;
            }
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
    auto unassignedCourses = checkUnassignedCourses();
    auto doubleBookings = checkDoubleBooking();
    
    detectedConflicts.insert(detectedConflicts.end(), courseOverlaps.begin(), courseOverlaps.end());
    detectedConflicts.insert(detectedConflicts.end(), missingPrereqs.begin(), missingPrereqs.end());
    detectedConflicts.insert(detectedConflicts.end(), studentOverload.begin(), studentOverload.end());
    detectedConflicts.insert(detectedConflicts.end(), facultyOverload.begin(), facultyOverload.end());
    detectedConflicts.insert(detectedConflicts.end(), roomCapacity.begin(), roomCapacity.end());
    detectedConflicts.insert(detectedConflicts.end(), circularPrereqs.begin(), circularPrereqs.end());
    detectedConflicts.insert(detectedConflicts.end(), unassignedCourses.begin(), unassignedCourses.end());
    detectedConflicts.insert(detectedConflicts.end(), doubleBookings.begin(), doubleBookings.end());
    
    return detectedConflicts;
}

void ConsistencyChecker::displayConflicts() const {
    for (const auto& conflict : detectedConflicts) {
        std::cout << "[" << conflict.severity << "] " << conflict.type << ": " 
                  << conflict.description << std::endl;
    }
}

bool ConsistencyChecker::validateStudentEnrollment(const StudentID& studentId, const CourseID& courseId) {
    if (!students || !courses) return false;

    auto studentIt = students->find(studentId);
    auto courseIt = courses->find(courseId);
    if (studentIt == students->end() || courseIt == courses->end()) {
        return false;
    }

    Student* student = studentIt->second;
    Course* course = courseIt->second;

    for (const auto& prereq : course->getPrerequisites()) {
        if (!student->hasCompleted(prereq)) {
            return false;
        }
    }

    if (course->isFull() && course->getEnrolledStudents().find(studentId) == course->getEnrolledStudents().end()) {
        return false;
    }

    return true;
}

bool ConsistencyChecker::validateFacultyAssignment(const FacultyID& facultyId, const CourseID& courseId) {
    if (!faculty || !courses) return false;

    auto facultyIt = faculty->find(facultyId);
    auto courseIt = courses->find(courseId);
    if (facultyIt == faculty->end() || courseIt == courses->end()) {
        return false;
    }

    Faculty* fac = facultyIt->second;
    return fac->getAssignedCourses().count(courseId) > 0 && fac->getAssignedCourses().size() <= static_cast<size_t>(fac->getMaxCourseLoad());
}

bool ConsistencyChecker::validateRoomAssignment(const CourseID& courseId, const RoomID& roomId) {
    if (!courses || !rooms) return false;

    auto courseIt = courses->find(courseId);
    auto roomIt = rooms->find(roomId);
    if (courseIt == courses->end() || roomIt == rooms->end()) {
        return false;
    }

    Course* course = courseIt->second;
    Room* room = roomIt->second;

    return room->hasCapacityFor(static_cast<int>(course->getEnrolledStudents().size())) &&
           room->getScheduledCourses().count(courseId) > 0;
}

std::set<StudentID> ConsistencyChecker::findStudentsInConflictingCourses() {
    std::set<StudentID> result;
    for (const auto& conflict : checkMissingPrerequisites()) {
        for (const auto& entity : conflict.involvedEntities) {
            if (students && students->find(entity) != students->end()) {
                result.insert(entity);
            }
        }
    }
    return result;
}

std::set<CourseID> ConsistencyChecker::findCoursesWithMissingPrerequisites() {
    std::set<CourseID> coursesWithIssues;
    for (const auto& conflict : checkMissingPrerequisites()) {
        for (const auto& entity : conflict.involvedEntities) {
            if (courses && courses->find(entity) != courses->end()) {
                coursesWithIssues.insert(entity);
            }
        }
    }
    return coursesWithIssues;
}

std::set<FacultyID> ConsistencyChecker::findOverloadedFaculty() {
    std::set<FacultyID> overloaded;
    for (const auto& conflict : checkFacultyOverload()) {
        for (const auto& entity : conflict.involvedEntities) {
            if (faculty && faculty->find(entity) != faculty->end()) {
                overloaded.insert(entity);
            }
        }
    }
    return overloaded;
}

bool ConsistencyChecker::checkRelationConsistency(const RelationsModule<std::string>& relation) {
    const auto& pairs = relation.getPairs();
    const auto domain = relation.getDomain();
    const auto codomain = relation.getCodomain();

    for (const auto& [a, b] : pairs) {
        if (!domain.empty() && !domain.count(a)) {
            return false;
        }
        if (!codomain.empty() && !codomain.count(b)) {
            return false;
        }
    }

    return true;
}

std::vector<std::string> ConsistencyChecker::suggestFixes(const Conflict& conflict) {
    std::vector<std::string> suggestions;

    if (conflict.type == "Missing Prerequisite") {
        suggestions.push_back("Enroll student in prerequisite courses first");
        suggestions.push_back("Review curriculum plan for " + conflict.involvedEntities[0]);
    } else if (conflict.type == "Course Overload" || conflict.type == "Credit Overload") {
        suggestions.push_back("Reduce course load for " + conflict.involvedEntities[0]);
        suggestions.push_back("Consider offering alternate sections");
    } else if (conflict.type == "Faculty Overload") {
        suggestions.push_back("Assign additional faculty to share the load");
    } else if (conflict.type == "Room Overcapacity") {
        suggestions.push_back("Move course to a larger room");
        suggestions.push_back("Split class into multiple sections");
    } else if (conflict.type == "Unassigned Course") {
        suggestions.push_back("Assign a faculty member to course " + conflict.involvedEntities[0]);
    } else if (conflict.type == "Room Double Booking") {
        suggestions.push_back("Adjust room assignments to resolve overlap for " + conflict.involvedEntities[0]);
    }

    if (suggestions.empty()) {
        suggestions.push_back("Review manual scheduling for " + conflict.type);
    }

    return suggestions;
}

void ConsistencyChecker::displayConflictsByType(const std::string& type) const {
    for (const auto& conflict : detectedConflicts) {
        if (conflict.type == type) {
            std::cout << "[" << conflict.severity << "] " << conflict.description << std::endl;
        }
    }
}

void ConsistencyChecker::displayConflictsBySeverity(const std::string& severity) const {
    for (const auto& conflict : detectedConflicts) {
        if (conflict.severity == severity) {
            std::cout << conflict.type << ": " << conflict.description << std::endl;
        }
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
