#include "../include/Course.h"

Course::Course(const CourseID& id, const std::string& name, int credits, int capacity)
    : id(id), name(name), credits(credits), capacity(capacity) {}

void Course::addPrerequisite(const CourseID& prereqId) {
    if (!hasPrerequisite(prereqId)) {
        prerequisites.push_back(prereqId);
    }
}

void Course::removePrerequisite(const CourseID& prereqId) {
    auto it = std::find(prerequisites.begin(), prerequisites.end(), prereqId);
    if (it != prerequisites.end()) {
        prerequisites.erase(it);
    }
}

bool Course::hasPrerequisite(const CourseID& prereqId) const {
    return std::find(prerequisites.begin(), prerequisites.end(), prereqId) != prerequisites.end();
}

bool Course::enrollStudent(const StudentID& studentId) {
    if (isFull()) {
        return false;
    }
    return enrolledStudents.insert(studentId).second;
}

bool Course::dropStudent(const StudentID& studentId) {
    return enrolledStudents.erase(studentId) > 0;
}

void Course::addEnrollmentRecord(const StudentID& studentId) {
    enrolledStudents.insert(studentId);
}

void Course::display() const {
    std::cout << "Course ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Credits: " << credits << std::endl;
    std::cout << "Capacity: " << enrolledStudents.size() << "/" << capacity << std::endl;
    
    std::cout << "Prerequisites: ";
    if (prerequisites.empty()) {
        std::cout << "None";
    } else {
        for (const auto& prereq : prerequisites) {
            std::cout << prereq << " ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "Enrolled Students: " << enrolledStudents.size() << std::endl;
}
