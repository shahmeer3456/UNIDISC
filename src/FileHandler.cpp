#include "../include/FileHandler.h"
#include <filesystem>
#include <sstream>

namespace fs = std::filesystem;

FileHandler::FileHandler(const std::string& directory) 
    : dataDirectory(directory) {
    studentsFile = dataDirectory + "/students.csv";
    coursesFile = dataDirectory + "/courses.csv";
    facultyFile = dataDirectory + "/faculty.csv";
    roomsFile = dataDirectory + "/rooms.csv";
    enrollmentsFile = dataDirectory + "/enrollments.csv";
    assignmentsFile = dataDirectory + "/assignments.csv";
}

bool FileHandler::initialize() {
    try {
        if (!fs::exists(dataDirectory)) {
            fs::create_directories(dataDirectory);
        }
        
        // Create empty files if they don't exist
        if (!fileExists(studentsFile)) {
            std::ofstream file(studentsFile);
            file << "StudentID,Name,Semester\n";
            file.close();
        }
        
        if (!fileExists(coursesFile)) {
            std::ofstream file(coursesFile);
            file << "CourseID,Name,Credits,Capacity,Prerequisites\n";
            file.close();
        }
        
        if (!fileExists(facultyFile)) {
            std::ofstream file(facultyFile);
            file << "FacultyID,Name,Department\n";
            file.close();
        }
        
        if (!fileExists(roomsFile)) {
            std::ofstream file(roomsFile);
            file << "RoomID,Building,Capacity,Type\n";
            file.close();
        }
        
        if (!fileExists(enrollmentsFile)) {
            std::ofstream file(enrollmentsFile);
            file << "StudentID,CourseID,Status\n";
            file.close();
        }
        
        if (!fileExists(assignmentsFile)) {
            std::ofstream file(assignmentsFile);
            file << "FacultyID,CourseID\n";
            file.close();
        }
        
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error initializing file handler: " << e.what() << std::endl;
        return false;
    }
}

std::vector<std::string> FileHandler::parseLine(const std::string& line, char delimiter) {
    std::vector<std::string> tokens;
    std::string token;
    bool inQuotes = false;
    
    for (char ch : line) {
        if (ch == '\"') {
            inQuotes = !inQuotes;
        } else if (ch == delimiter && !inQuotes) {
            tokens.push_back(Utils::trim(token));
            token.clear();
        } else {
            token += ch;
        }
    }
    
    if (!token.empty()) {
        tokens.push_back(Utils::trim(token));
    }
    
    return tokens;
}

std::string FileHandler::escapeCsv(const std::string& value) {
    if (value.find(',') != std::string::npos || 
        value.find('\"') != std::string::npos ||
        value.find('\n') != std::string::npos) {
        std::string escaped = "\"";
        for (char ch : value) {
            if (ch == '\"') escaped += "\"\"";
            else escaped += ch;
        }
        escaped += "\"";
        return escaped;
    }
    return value;
}

std::string FileHandler::unescapeCsv(const std::string& value) {
    if (value.empty()) return value;
    
    std::string unescaped = value;
    if (unescaped.front() == '\"' && unescaped.back() == '\"') {
        unescaped = unescaped.substr(1, unescaped.length() - 2);
        // Replace "" with "
        size_t pos = 0;
        while ((pos = unescaped.find("\"\"", pos)) != std::string::npos) {
            unescaped.replace(pos, 2, "\"");
            pos += 1;
        }
    }
    return unescaped;
}

bool FileHandler::fileExists(const std::string& filename) {
    return fs::exists(filename);
}

// Student operations
bool FileHandler::saveStudents(const std::map<StudentID, Student*>& students) {
    try {
        std::ofstream file(studentsFile);
        if (!file.is_open()) return false;
        
        file << "StudentID,Name,Semester\n";
        
        for (const auto& [id, student] : students) {
            file << escapeCsv(student->getID()) << ","
                 << escapeCsv(student->getName()) << ","
                 << student->getSemester() << "\n";
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving students: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::loadStudents(std::map<StudentID, Student*>& students) {
    try {
        std::ifstream file(studentsFile);
        if (!file.is_open()) return false;
        
        std::string line;
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 3) {
                StudentID id = unescapeCsv(tokens[0]);
                std::string name = unescapeCsv(tokens[1]);
                int semester = std::stoi(tokens[2]);
                
                students[id] = new Student(id, name, semester);
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading students: " << e.what() << std::endl;
        return false;
    }
}

// Course operations
bool FileHandler::saveCourses(const std::map<CourseID, Course*>& courses) {
    try {
        std::ofstream file(coursesFile);
        if (!file.is_open()) return false;
        
        file << "CourseID,Name,Credits,Capacity,Prerequisites\n";
        
        for (const auto& [id, course] : courses) {
            // Build prerequisites string
            std::string prereqs;
            const auto& prerequisites = course->getPrerequisites();
            for (size_t i = 0; i < prerequisites.size(); ++i) {
                if (i > 0) prereqs += ";";
                prereqs += prerequisites[i];
            }
            
            file << escapeCsv(course->getID()) << ","
                 << escapeCsv(course->getName()) << ","
                 << course->getCredits() << ","
                 << course->getCapacity() << ","
                 << escapeCsv(prereqs) << "\n";
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving courses: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::loadCourses(std::map<CourseID, Course*>& courses) {
    try {
        std::ifstream file(coursesFile);
        if (!file.is_open()) return false;
        
        std::string line;
        std::getline(file, line); // Skip header
        
        // First pass: create all courses
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 4) {
                CourseID id = unescapeCsv(tokens[0]);
                std::string name = unescapeCsv(tokens[1]);
                int credits = std::stoi(tokens[2]);
                int capacity = std::stoi(tokens[3]);
                
                courses[id] = new Course(id, name, credits, capacity);
            }
        }
        
        file.close();
        
        // Second pass: add prerequisites
        file.open(coursesFile);
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 5) {
                CourseID id = unescapeCsv(tokens[0]);
                std::string prereqStr = unescapeCsv(tokens[4]);
                
                if (!prereqStr.empty() && courses.count(id)) {
                    auto prereqs = Utils::split(prereqStr, ';');
                    for (const auto& prereq : prereqs) {
                        if (!prereq.empty()) {
                            courses[id]->addPrerequisite(prereq);
                        }
                    }
                }
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading courses: " << e.what() << std::endl;
        return false;
    }
}

// Faculty operations
bool FileHandler::saveFaculty(const std::map<FacultyID, Faculty*>& faculty) {
    try {
        std::ofstream file(facultyFile);
        if (!file.is_open()) return false;
        
        file << "FacultyID,Name,Department\n";
        
        for (const auto& [id, fac] : faculty) {
            file << escapeCsv(fac->getID()) << ","
                 << escapeCsv(fac->getName()) << ","
                 << escapeCsv(fac->getDepartment()) << "\n";
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving faculty: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::loadFaculty(std::map<FacultyID, Faculty*>& faculty) {
    try {
        std::ifstream file(facultyFile);
        if (!file.is_open()) return false;
        
        std::string line;
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 3) {
                FacultyID id = unescapeCsv(tokens[0]);
                std::string name = unescapeCsv(tokens[1]);
                std::string dept = unescapeCsv(tokens[2]);
                
                faculty[id] = new Faculty(id, name, dept);
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading faculty: " << e.what() << std::endl;
        return false;
    }
}

// Room operations
bool FileHandler::saveRooms(const std::map<RoomID, Room*>& rooms) {
    try {
        std::ofstream file(roomsFile);
        if (!file.is_open()) return false;
        
        file << "RoomID,Building,Capacity,Type\n";
        
        for (const auto& [id, room] : rooms) {
            file << escapeCsv(room->getID()) << ","
                 << escapeCsv(room->getBuilding()) << ","
                 << room->getCapacity() << ","
                 << escapeCsv(room->getType()) << "\n";
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving rooms: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::loadRooms(std::map<RoomID, Room*>& rooms) {
    try {
        std::ifstream file(roomsFile);
        if (!file.is_open()) return false;
        
        std::string line;
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 4) {
                RoomID id = unescapeCsv(tokens[0]);
                std::string building = unescapeCsv(tokens[1]);
                int capacity = std::stoi(tokens[2]);
                std::string type = unescapeCsv(tokens[3]);
                
                rooms[id] = new Room(id, building, capacity, type);
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading rooms: " << e.what() << std::endl;
        return false;
    }
}

// Enrollment operations
bool FileHandler::saveEnrollments(const std::map<StudentID, Student*>& students) {
    try {
        std::ofstream file(enrollmentsFile);
        if (!file.is_open()) return false;
        
        file << "StudentID,CourseID,Status\n";
        
        for (const auto& [id, student] : students) {
            // Save completed courses
            for (const auto& courseId : student->getCompletedCourses()) {
                file << escapeCsv(id) << ","
                     << escapeCsv(courseId) << ","
                     << "completed\n";
            }
            
            // Save enrolled courses
            for (const auto& courseId : student->getEnrolledCourses()) {
                file << escapeCsv(id) << ","
                     << escapeCsv(courseId) << ","
                     << "enrolled\n";
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving enrollments: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::loadEnrollments(std::map<StudentID, Student*>& students, 
                                  const std::map<CourseID, Course*>& courses) {
    (void)courses; // Parameter reserved for future validation
    try {
        std::ifstream file(enrollmentsFile);
        if (!file.is_open()) return false;
        
        std::string line;
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 3) {
                StudentID studentId = unescapeCsv(tokens[0]);
                CourseID courseId = unescapeCsv(tokens[1]);
                std::string status = unescapeCsv(tokens[2]);
                
                if (students.count(studentId)) {
                    if (status == "completed") {
                        students[studentId]->addCompletedCourseRecord(courseId);
                    } else if (status == "enrolled") {
                        students[studentId]->enrollCourse(courseId);
                    }
                }
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading enrollments: " << e.what() << std::endl;
        return false;
    }
}

// Assignment operations
bool FileHandler::saveAssignments(const std::map<FacultyID, Faculty*>& faculty) {
    try {
        std::ofstream file(assignmentsFile);
        if (!file.is_open()) return false;
        
        file << "FacultyID,CourseID\n";
        
        for (const auto& [id, fac] : faculty) {
            for (const auto& courseId : fac->getAssignedCourses()) {
                file << escapeCsv(id) << ","
                     << escapeCsv(courseId) << "\n";
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error saving assignments: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::loadAssignments(std::map<FacultyID, Faculty*>& faculty,
                                  const std::map<CourseID, Course*>& courses) {
    (void)courses; // Parameter reserved for future validation
    try {
        std::ifstream file(assignmentsFile);
        if (!file.is_open()) return false;
        
        std::string line;
        std::getline(file, line); // Skip header
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            auto tokens = parseLine(line);
            if (tokens.size() >= 2) {
                FacultyID facultyId = unescapeCsv(tokens[0]);
                CourseID courseId = unescapeCsv(tokens[1]);
                
                if (faculty.count(facultyId)) {
                    faculty[facultyId]->assignCourse(courseId);
                }
            }
        }
        
        file.close();
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error loading assignments: " << e.what() << std::endl;
        return false;
    }
}

bool FileHandler::createDefaultData() {
    // This will be called if no data files exist
    // Creates sample data for initial testing
    return initialize();
}

void FileHandler::clearAllData() {
    try {
        if (fs::exists(dataDirectory)) {
            fs::remove_all(dataDirectory);
        }
        initialize();
    } catch (const std::exception& e) {
        std::cerr << "Error clearing data: " << e.what() << std::endl;
    }
}
