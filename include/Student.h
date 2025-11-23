#ifndef STUDENT_H
#define STUDENT_H

#include "Common.h"

class Student {
private:
    StudentID id;
    std::string name;
    std::set<CourseID> enrolledCourses;
    std::set<CourseID> completedCourses;
    int semester;
    
public:
    Student(const StudentID& id, const std::string& name, int semester = 1);
    
    // Getters
    StudentID getID() const { return id; }
    std::string getName() const { return name; }
    int getSemester() const { return semester; }
    const std::set<CourseID>& getEnrolledCourses() const { return enrolledCourses; }
    const std::set<CourseID>& getCompletedCourses() const { return completedCourses; }
    
    // Setters
    void setSemester(int sem) { semester = sem; }
    
    // Course management
    bool enrollCourse(const CourseID& courseId);
    bool dropCourse(const CourseID& courseId);
    bool completeCourse(const CourseID& courseId);
    bool hasCompleted(const CourseID& courseId) const;
    bool isEnrolled(const CourseID& courseId) const;
    void addCompletedCourseRecord(const CourseID& courseId);
    bool removeCompletedCourse(const CourseID& courseId);
    
    // Display
    void display() const;
    
    // Comparison operators for set storage
    bool operator<(const Student& other) const { return id < other.id; }
    bool operator==(const Student& other) const { return id == other.id; }
};

#endif // STUDENT_H
