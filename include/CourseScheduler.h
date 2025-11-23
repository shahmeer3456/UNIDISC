#ifndef COURSE_SCHEDULER_H
#define COURSE_SCHEDULER_H

#include "Common.h"
#include "Course.h"
#include "Student.h"

// Module 1: Course & Scheduling Module (20 marks)
class CourseScheduler {
private:
    std::map<CourseID, Course*> courses;
    std::map<CourseID, std::vector<std::vector<CourseID>>> memoizedSequences;
    
    // Helper for generating sequences
    void generateSequencesHelper(
        const CourseID& courseId,
        std::vector<CourseID>& currentPath,
        std::set<CourseID>& visited,
        std::vector<std::vector<CourseID>>& allSequences
    );
    
    // Topological sort for prerequisite ordering
    bool topologicalSortUtil(
        const CourseID& courseId,
        std::set<CourseID>& visited,
        std::set<CourseID>& recursionStack,
        std::vector<CourseID>& sorted
    );
    
public:
    CourseScheduler() = default;
    
    // Course management
    void addCourse(Course* course);
    Course* getCourse(const CourseID& id);
    
    // Generate all valid course sequences (uses recursion + memoization)
    std::vector<std::vector<CourseID>> generateValidSequences(const CourseID& targetCourse);
    
    // Generate optimal schedule for a student
    std::vector<CourseID> generateOptimalSchedule(
        const Student& student,
        const std::vector<CourseID>& desiredCourses
    );
    
    // Verify if a sequence is valid
    bool isValidSequence(const std::vector<CourseID>& sequence);
    
    // Detect circular dependencies
    bool hasCircularDependency(const CourseID& courseId);
    
    // Get all courses with no prerequisites
    std::vector<CourseID> getFoundationCourses();
    
    // Display
    void displayAllCourses() const;
    void displayCourseTree(const CourseID& courseId, int level = 0) const;
};

#endif // COURSE_SCHEDULER_H
