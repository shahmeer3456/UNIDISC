#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include "Common.h"
#include "Student.h"
#include "Course.h"
#include "Faculty.h"
#include "Room.h"
#include <fstream>

// File Handler for persistent data storage
class FileHandler {
private:
    std::string dataDirectory;
    
    // File paths
    std::string studentsFile;
    std::string coursesFile;
    std::string facultyFile;
    std::string roomsFile;
    std::string enrollmentsFile;
    std::string assignmentsFile;
    
    // Helper methods
    std::vector<std::string> parseLine(const std::string& line, char delimiter = ',');
    std::string escapeCsv(const std::string& value);
    std::string unescapeCsv(const std::string& value);
    
public:
    FileHandler(const std::string& directory = "data");
    
    // Initialize data directory and files
    bool initialize();
    
    // Student operations
    bool saveStudents(const std::map<StudentID, Student*>& students);
    bool loadStudents(std::map<StudentID, Student*>& students);
    
    // Course operations
    bool saveCourses(const std::map<CourseID, Course*>& courses);
    bool loadCourses(std::map<CourseID, Course*>& courses);
    
    // Faculty operations
    bool saveFaculty(const std::map<FacultyID, Faculty*>& faculty);
    bool loadFaculty(std::map<FacultyID, Faculty*>& faculty);
    
    // Room operations
    bool saveRooms(const std::map<RoomID, Room*>& rooms);
    bool loadRooms(std::map<RoomID, Room*>& rooms);
    
    // Enrollment operations
    bool saveEnrollments(const std::map<StudentID, Student*>& students);
    bool loadEnrollments(std::map<StudentID, Student*>& students, 
                        const std::map<CourseID, Course*>& courses);
    
    // Faculty-Course assignments
    bool saveAssignments(const std::map<FacultyID, Faculty*>& faculty);
    bool loadAssignments(std::map<FacultyID, Faculty*>& faculty,
                        const std::map<CourseID, Course*>& courses);
    
    // Utility
    bool fileExists(const std::string& filename);
    bool createDefaultData();
    void clearAllData();
    
    // Export/Import
    bool exportToBackup(const std::string& backupPath);
    bool importFromBackup(const std::string& backupPath);
};

#endif // FILE_HANDLER_H
