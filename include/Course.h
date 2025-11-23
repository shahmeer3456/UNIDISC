#ifndef COURSE_H
#define COURSE_H

#include "Common.h"

class Course {
private:
    CourseID id;
    std::string name;
    std::vector<CourseID> prerequisites;
    int credits;
    int capacity;
    std::set<StudentID> enrolledStudents;
    
public:
    Course(const CourseID& id, const std::string& name, int credits = 3, int capacity = 40);
    
    // Getters
    CourseID getID() const { return id; }
    std::string getName() const { return name; }
    int getCredits() const { return credits; }
    int getCapacity() const { return capacity; }
    const std::vector<CourseID>& getPrerequisites() const { return prerequisites; }
    const std::set<StudentID>& getEnrolledStudents() const { return enrolledStudents; }
    
    // Setters
    void setCapacity(int cap) { capacity = cap; }
    
    // Prerequisite management
    void addPrerequisite(const CourseID& prereqId);
    void removePrerequisite(const CourseID& prereqId);
    bool hasPrerequisite(const CourseID& prereqId) const;
    
    // Student enrollment
    bool enrollStudent(const StudentID& studentId);
    bool dropStudent(const StudentID& studentId);
    bool isFull() const { return enrolledStudents.size() >= static_cast<size_t>(capacity); }
    void addEnrollmentRecord(const StudentID& studentId);
    
    // Display
    void display() const;
    
    // Comparison operators
    bool operator<(const Course& other) const { return id < other.id; }
    bool operator==(const Course& other) const { return id == other.id; }
};

#endif // COURSE_H
