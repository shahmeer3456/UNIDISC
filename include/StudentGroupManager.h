#ifndef STUDENT_GROUP_MANAGER_H
#define STUDENT_GROUP_MANAGER_H

#include "Common.h"
#include "Student.h"

// Module 2: Student Group Combination Module (15 marks)
class StudentGroupManager {
private:
    std::vector<Student*> students;
    std::map<std::string, std::vector<std::vector<StudentID>>> groupAssignments;
    
    // Helper for generating combinations
    void generateCombinationsHelper(
        const std::vector<StudentID>& elements,
        int start,
        int k,
        std::vector<StudentID>& current,
        std::vector<std::vector<StudentID>>& result
    );
    
    // Calculate binomial coefficient (n choose k)
    long long binomialCoefficient(int n, int k);
    
    // Factorial calculation with memoization
    std::map<int, long long> factorialCache;
    long long factorial(int n);
    
public:
    StudentGroupManager() = default;
    
    // Student management
    void addStudent(Student* student);
    Student* getStudent(const StudentID& id);
    
    // Generate all possible combinations of k students from n
    std::vector<std::vector<StudentID>> generateGroupCombinations(int groupSize);
    
    // Generate combinations from specific set
    std::vector<std::vector<StudentID>> generateCombinations(
        const std::vector<StudentID>& studentIds,
        int groupSize
    );
    
    // Assign students to project groups optimally
    std::vector<std::vector<StudentID>> assignProjectGroups(
        int groupSize,
        const std::string& assignmentName
    );
    
    // Assign students to lab sessions
    std::map<int, std::vector<StudentID>> assignLabSessions(
        int sessionsCount,
        int maxPerSession
    );
    
    // Calculate total possible combinations
    long long calculateTotalCombinations(int n, int k);
    
    // Find students in specific course
    std::vector<StudentID> getStudentsInCourse(const CourseID& courseId);
    
    // Display
    void displayAllStudents() const;
    void displayGroupAssignments(const std::string& assignmentName) const;
};

#endif // STUDENT_GROUP_MANAGER_H
