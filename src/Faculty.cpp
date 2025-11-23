#include "../include/Faculty.h"

Faculty::Faculty(const FacultyID& id, const std::string& name, const std::string& dept, int maxLoad)
    : id(id), name(name), department(dept), maxCourseLoad(maxLoad) {}

bool Faculty::assignCourse(const CourseID& courseId) {
    if (!canTeachMore()) {
        return false;
    }
    return assignedCourses.insert(courseId).second;
}

bool Faculty::removeCourse(const CourseID& courseId) {
    return assignedCourses.erase(courseId) > 0;
}

void Faculty::display() const {
    std::cout << "Faculty ID: " << id << std::endl;
    std::cout << "Name: " << name << std::endl;
    std::cout << "Department: " << department << std::endl;
    std::cout << "Course Load: " << assignedCourses.size() << "/" << maxCourseLoad << std::endl;
    
    std::cout << "Assigned Courses: ";
    if (assignedCourses.empty()) {
        std::cout << "None";
    } else {
        for (const auto& course : assignedCourses) {
            std::cout << course << " ";
        }
    }
    std::cout << std::endl;
}
