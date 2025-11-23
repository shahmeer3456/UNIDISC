#ifndef CONSISTENCY_CHECKER_H
#define CONSISTENCY_CHECKER_H

#include "Common.h"
#include "Student.h"
#include "Course.h"
#include "Faculty.h"
#include "Room.h"
#include "SetOperations.h"
#include "RelationsModule.h"

// Module 9: Consistency Checker Module (15 marks)
class ConsistencyChecker {
private:
    struct Conflict {
        std::string type;
        std::string description;
        std::vector<std::string> involvedEntities;
        std::string severity; // "Critical", "Warning", "Info"
        
        Conflict(const std::string& t, const std::string& d, 
                const std::vector<std::string>& entities, const std::string& s = "Warning")
            : type(t), description(d), involvedEntities(entities), severity(s) {}
    };
    
    std::vector<Conflict> detectedConflicts;
    
    // Reference to university data
    std::map<StudentID, Student*>* students;
    std::map<CourseID, Course*>* courses;
    std::map<FacultyID, Faculty*>* faculty;
    std::map<RoomID, Room*>* rooms;
    
public:
    ConsistencyChecker() : students(nullptr), courses(nullptr), 
                          faculty(nullptr), rooms(nullptr) {}
    
    // Set data references
    void setStudents(std::map<StudentID, Student*>* s) { students = s; }
    void setCourses(std::map<CourseID, Course*>* c) { courses = c; }
    void setFaculty(std::map<FacultyID, Faculty*>* f) { faculty = f; }
    void setRooms(std::map<RoomID, Room*>* r) { rooms = r; }
    
    // Check for various conflicts
    std::vector<Conflict> checkCourseOverlaps();
    std::vector<Conflict> checkMissingPrerequisites();
    std::vector<Conflict> checkStudentOverload();
    std::vector<Conflict> checkFacultyOverload();
    std::vector<Conflict> checkRoomCapacity();
    std::vector<Conflict> checkCircularPrerequisites();
    std::vector<Conflict> checkUnassignedCourses();
    std::vector<Conflict> checkDoubleBooking();
    
    // Run all checks
    std::vector<Conflict> runAllChecks();
    
    // Specific validations
    bool validateStudentEnrollment(const StudentID& studentId, const CourseID& courseId);
    bool validateFacultyAssignment(const FacultyID& facultyId, const CourseID& courseId);
    bool validateRoomAssignment(const CourseID& courseId, const RoomID& roomId);
    
    // Set operations for conflict detection
    std::set<StudentID> findStudentsInConflictingCourses();
    std::set<CourseID> findCoursesWithMissingPrerequisites();
    std::set<FacultyID> findOverloadedFaculty();
    
    // Relation-based checks
    bool checkRelationConsistency(const RelationsModule<std::string>& relation);
    
    // Fix suggestions
    std::vector<std::string> suggestFixes(const Conflict& conflict);
    
    // Display
    void displayConflicts() const;
    void displayConflictsByType(const std::string& type) const;
    void displayConflictsBySeverity(const std::string& severity) const;
    
    // Statistics
    int getConflictCount() const { return detectedConflicts.size(); }
    int getCriticalConflictCount() const;
    bool hasConflicts() const { return !detectedConflicts.empty(); }
    
    // Clear conflicts
    void clearConflicts() { detectedConflicts.clear(); }
};

#endif // CONSISTENCY_CHECKER_H
