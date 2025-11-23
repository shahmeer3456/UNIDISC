#ifndef UNIVERSITY_SYSTEM_H
#define UNIVERSITY_SYSTEM_H

#include "Common.h"
#include "Student.h"
#include "Course.h"
#include "Faculty.h"
#include "Room.h"
#include "CourseScheduler.h"
#include "StudentGroupManager.h"
#include "InductionVerifier.h"
#include "LogicEngine.h"
#include "SetOperations.h"
#include "RelationsModule.h"
#include "FunctionsModule.h"
#include "ProofVerifier.h"
#include "ConsistencyChecker.h"
#include "FileHandler.h"

// Main University System integrating all modules
class UniversitySystem {
private:
    // Entity storage
    std::map<StudentID, Student*> students;
    std::map<CourseID, Course*> courses;
    std::map<FacultyID, Faculty*> faculty;
    std::map<RoomID, Room*> rooms;
    
    // Modules
    CourseScheduler courseScheduler;
    StudentGroupManager groupManager;
    InductionVerifier inductionVerifier;
    LogicEngine logicEngine;
    ProofVerifier proofVerifier;
    ConsistencyChecker consistencyChecker;
    
    // Set operations
    StudentSet studentSets;
    CourseSet courseSets;
    FacultySet facultySets;
    RoomSet roomSets;
    
    // Relations
    StudentCourseRelation studentCourseRel;
    FacultyCourseRelation facultyCourseRel;
    CourseRoomRelation courseRoomRel;
    
    // Functions
    CourseFacultyMapping courseFacultyMap;
    
    // System state
    bool initialized;
    std::string universityName;
    
    // File handler for persistence
    FileHandler fileHandler;
    
public:
    UniversitySystem(const std::string& name = "FAST University");
    ~UniversitySystem();
    
    // Entity management
    void addStudent(const StudentID& id, const std::string& name, int semester);
    void addCourse(const CourseID& id, const std::string& name, int credits, int capacity);
    void addFaculty(const FacultyID& id, const std::string& name, const std::string& dept);
    void addRoom(const RoomID& id, const std::string& building, int capacity, const std::string& type);
    
    // Delete methods
    bool deleteStudent(const StudentID& id);
    bool deleteCourse(const CourseID& id);
    bool deleteFaculty(const FacultyID& id);
    bool deleteRoom(const RoomID& id);
    
    // Get entities
    Student* getStudent(const StudentID& id);
    Course* getCourse(const CourseID& id);
    Faculty* getFaculty(const FacultyID& id);
    Room* getRoom(const RoomID& id);
    
    // Module access
    CourseScheduler* getCourseScheduler() { return &courseScheduler; }
    StudentGroupManager* getGroupManager() { return &groupManager; }
    InductionVerifier* getInductionVerifier() { return &inductionVerifier; }
    LogicEngine* getLogicEngine() { return &logicEngine; }
    ProofVerifier* getProofVerifier() { return &proofVerifier; }
    ConsistencyChecker* getConsistencyChecker() { return &consistencyChecker; }
    
    // High-level operations
    bool enrollStudentInCourse(const StudentID& studentId, const CourseID& courseId);
    bool dropEnrollment(const StudentID& studentId, const CourseID& courseId);
    bool markCourseCompleted(const StudentID& studentId, const CourseID& courseId);
    bool removeCompletionRecord(const StudentID& studentId, const CourseID& courseId);
    bool assignFacultyToCourse(const FacultyID& facultyId, const CourseID& courseId);
    bool assignRoomToCourse(const CourseID& courseId, const RoomID& roomId);
    
    // System operations
    void initializeSystem();
    void loadSampleData();
    void runConsistencyCheck();
    
    // File operations
    bool saveAllData();
    bool loadAllData();
    bool hasDataFiles();
    
    // Display
    void displaySystemStatus() const;
    void displayAllEntities() const;
    
    // Statistics
    int getStudentCount() const { return students.size(); }
    int getCourseCount() const { return courses.size(); }
    int getFacultyCount() const { return faculty.size(); }
    int getRoomCount() const { return rooms.size(); }
    
    // Accessors for GUI iteration
    const std::map<StudentID, Student*>& getAllStudents() const { return students; }
    const std::map<CourseID, Course*>& getAllCourses() const { return courses; }
    const std::map<FacultyID, Faculty*>& getAllFaculty() const { return faculty; }
    const std::map<RoomID, Room*>& getAllRooms() const { return rooms; }
};

#endif // UNIVERSITY_SYSTEM_H
