#include "../include/Student.h"

Student::Student(const StudentID& id, const std::string& name, int semester)
    : id(id), name(name), semester(semester) {}

bool Student::enrollCourse(const CourseID& courseId) {
    if (isEnrolled(courseId)) {
        return false;
    }
    enrolledCourses.insert(courseId);
    return true;
}

bool Student::dropCourse(const CourseID& courseId) {
    return enrolledCourses.erase(courseId) > 0;
}

bool Student::completeCourse(const CourseID& courseId) {
    if (!isEnrolled(courseId)) {
        return false;
    }
    enrolledCourses.erase(courseId);
    completedCourses.insert(courseId);
    return true;
}

bool Student::hasCompleted(const CourseID& courseId) const {
    return completedCourses.find(courseId) != completedCourses.end();
}

bool Student::isEnrolled(const CourseID& courseId) const {
    return enrolledCourses.find(courseId) != enrolledCourses.end();
}

void Student::addCompletedCourseRecord(const CourseID& courseId) {
    completedCourses.insert(courseId);
}

bool Student::removeCompletedCourse(const CourseID& courseId) {
    return completedCourses.erase(courseId) > 0;
}

void Student::display() const {
    std::cout << "Student ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Semester: " << semester << std::endl;
    
    std::cout << "Enrolled Courses: ";
    if (enrolledCourses.empty()) {
        std::cout << "None";
    } else {
        for (const auto& course : enrolledCourses) {
            std::cout << course << " ";
        }
    }
    std::cout << std::endl;
    
    std::cout << "Completed Courses: ";
    if (completedCourses.empty()) {
        std::cout << "None";
    } else {
        for (const auto& course : completedCourses) {
            std::cout << course << " ";
        }
    }
    std::cout << std::endl;
}
