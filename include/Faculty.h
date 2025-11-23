#ifndef FACULTY_H
#define FACULTY_H

#include "Common.h"

class Faculty {
private:
    FacultyID id;
    std::string name;
    std::string department;
    std::set<CourseID> assignedCourses;
    int maxCourseLoad;
    
public:
    Faculty(const FacultyID& id, const std::string& name, const std::string& dept, int maxLoad = 3);
    
    // Getters
    FacultyID getID() const { return id; }
    std::string getName() const { return name; }
    std::string getDepartment() const { return department; }
    const std::set<CourseID>& getAssignedCourses() const { return assignedCourses; }
    int getMaxCourseLoad() const { return maxCourseLoad; }
    
    // Course assignment
    bool assignCourse(const CourseID& courseId);
    bool removeCourse(const CourseID& courseId);
    bool canTeachMore() const { return assignedCourses.size() < static_cast<size_t>(maxCourseLoad); }
    
    // Display
    void display() const;
    
    // Comparison operators
    bool operator<(const Faculty& other) const { return id < other.id; }
    bool operator==(const Faculty& other) const { return id == other.id; }
};

#endif // FACULTY_H
