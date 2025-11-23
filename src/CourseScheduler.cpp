#include "../include/CourseScheduler.h"
#include <queue>
#include <stack>

void CourseScheduler::addCourse(Course* course) {
    if (course) {
        courses[course->getID()] = course;
    }
}

Course* CourseScheduler::getCourse(const CourseID& id) {
    auto it = courses.find(id);
    return (it != courses.end()) ? it->second : nullptr;
}

void CourseScheduler::generateSequencesHelper(
    const CourseID& courseId,
    std::vector<CourseID>& currentPath,
    std::set<CourseID>& visited,
    std::vector<std::vector<CourseID>>& allSequences
) {
    Course* course = getCourse(courseId);
    if (!course) return;
    
    currentPath.push_back(courseId);
    visited.insert(courseId);
    
    const auto& prereqs = course->getPrerequisites();
    
    if (prereqs.empty()) {
        allSequences.push_back(currentPath);
    } else {
        for (const auto& prereq : prereqs) {
            if (visited.find(prereq) == visited.end()) {
                generateSequencesHelper(prereq, currentPath, visited, allSequences);
            }
        }
        allSequences.push_back(currentPath);
    }
    
    currentPath.pop_back();
    visited.erase(courseId);
}

std::vector<std::vector<CourseID>> CourseScheduler::generateValidSequences(const CourseID& targetCourse) {
    // Check memoization
    if (memoizedSequences.find(targetCourse) != memoizedSequences.end()) {
        return memoizedSequences[targetCourse];
    }
    
    std::vector<std::vector<CourseID>> sequences;
    std::vector<CourseID> currentPath;
    std::set<CourseID> visited;
    
    generateSequencesHelper(targetCourse, currentPath, visited, sequences);
    
    // Memoize result
    memoizedSequences[targetCourse] = sequences;
    
    return sequences;
}

bool CourseScheduler::topologicalSortUtil(
    const CourseID& courseId,
    std::set<CourseID>& visited,
    std::set<CourseID>& recursionStack,
    std::vector<CourseID>& sorted
) {
    Course* course = getCourse(courseId);
    if (!course) return false;
    
    visited.insert(courseId);
    recursionStack.insert(courseId);
    
    for (const auto& prereq : course->getPrerequisites()) {
        if (visited.find(prereq) == visited.end()) {
            if (!topologicalSortUtil(prereq, visited, recursionStack, sorted)) {
                return false;
            }
        } else if (recursionStack.find(prereq) != recursionStack.end()) {
            return false; // Cycle detected
        }
    }
    
    recursionStack.erase(courseId);
    sorted.push_back(courseId);
    return true;
}

std::vector<CourseID> CourseScheduler::generateOptimalSchedule(
    const Student& student,
    const std::vector<CourseID>& desiredCourses
) {
    std::vector<CourseID> schedule;
    std::set<CourseID> completed = student.getCompletedCourses();
    
    for (const auto& courseId : desiredCourses) {
        Course* course = getCourse(courseId);
        if (!course) continue;
        
        bool canEnroll = true;
        for (const auto& prereq : course->getPrerequisites()) {
            if (completed.find(prereq) == completed.end()) {
                canEnroll = false;
                break;
            }
        }
        
        if (canEnroll) {
            schedule.push_back(courseId);
        }
    }
    
    return schedule;
}

bool CourseScheduler::isValidSequence(const std::vector<CourseID>& sequence) {
    std::set<CourseID> completed;
    
    for (const auto& courseId : sequence) {
        Course* course = getCourse(courseId);
        if (!course) return false;
        
        for (const auto& prereq : course->getPrerequisites()) {
            if (completed.find(prereq) == completed.end()) {
                return false;
            }
        }
        
        completed.insert(courseId);
    }
    
    return true;
}

bool CourseScheduler::hasCircularDependency(const CourseID& courseId) {
    std::set<CourseID> visited;
    std::set<CourseID> recursionStack;
    std::vector<CourseID> sorted;
    
    return !topologicalSortUtil(courseId, visited, recursionStack, sorted);
}

std::vector<CourseID> CourseScheduler::getFoundationCourses() {
    std::vector<CourseID> foundation;
    
    for (const auto& [id, course] : courses) {
        if (course->getPrerequisites().empty()) {
            foundation.push_back(id);
        }
    }
    
    return foundation;
}

void CourseScheduler::displayAllCourses() const {
    Utils::printHeader("ALL COURSES");
    for (const auto& [id, course] : courses) {
        course->display();
        std::cout << std::endl;
    }
}

void CourseScheduler::displayCourseTree(const CourseID& courseId, int level) const {
    auto it = courses.find(courseId);
    if (it == courses.end()) return;
    
    Course* course = it->second;
    std::cout << std::string(level * 2, ' ') << "├─ " << courseId << ": " << course->getName() << std::endl;
    
    for (const auto& prereq : course->getPrerequisites()) {
        displayCourseTree(prereq, level + 1);
    }
}
