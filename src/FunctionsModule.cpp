#include "../include/FunctionsModule.h"

// CourseFacultyMapping implementation
void CourseFacultyMapping::assignFaculty(const CourseID& course, const FacultyID& faculty) {
    mappings[course] = faculty;
}

void CourseFacultyMapping::removeFaculty(const CourseID& course) {
    mappings.erase(course);
}

FacultyID CourseFacultyMapping::getFaculty(const CourseID& course) const {
    auto it = mappings.find(course);
    return (it != mappings.end()) ? it->second : "";
}

bool CourseFacultyMapping::isInjective() const {
    // Each course should map to exactly one faculty (function property)
    // For injectivity, each faculty should be assigned to at most one course
    std::set<FacultyID> assignedFaculty;
    
    for (const auto& [course, faculty] : mappings) {
        if (assignedFaculty.find(faculty) != assignedFaculty.end()) {
            return false; // Faculty assigned to multiple courses
        }
        assignedFaculty.insert(faculty);
    }
    
    return true;
}

std::set<CourseID> CourseFacultyMapping::getFacultyCourses(const FacultyID& faculty) const {
    std::set<CourseID> courses;
    
    for (const auto& [course, fac] : mappings) {
        if (fac == faculty) {
            courses.insert(course);
        }
    }
    
    return courses;
}

void CourseFacultyMapping::display() const {
    std::cout << "Course → Faculty Mapping:\n";
    for (const auto& [course, faculty] : mappings) {
        std::cout << "  " << course << " → " << faculty << std::endl;
    }
    std::cout << "Injective: " << (isInjective() ? "Yes" : "No") << std::endl;
}

// StudentCourseMapping implementation
void StudentCourseMapping::assignCourse(const StudentID& student, const CourseID& course) {
    mappings[student].insert(course);
}

void StudentCourseMapping::removeCourse(const StudentID& student, const CourseID& course) {
    mappings[student].erase(course);
}

std::set<CourseID> StudentCourseMapping::getStudentCourses(const StudentID& student) const {
    auto it = mappings.find(student);
    return (it != mappings.end()) ? it->second : std::set<CourseID>();
}

void StudentCourseMapping::display() const {
    std::cout << "Student → Courses Mapping:\n";
    for (const auto& [student, courses] : mappings) {
        std::cout << "  " << student << " → { ";
        for (const auto& course : courses) {
            std::cout << course << " ";
        }
        std::cout << "}\n";
    }
}

// FacultyRoomMapping implementation
void FacultyRoomMapping::assignRoom(const FacultyID& faculty, const RoomID& room) {
    mappings[faculty] = room;
}

void FacultyRoomMapping::removeRoom(const FacultyID& faculty) {
    mappings.erase(faculty);
}

RoomID FacultyRoomMapping::getRoom(const FacultyID& faculty) const {
    auto it = mappings.find(faculty);
    return (it != mappings.end()) ? it->second : "";
}

bool FacultyRoomMapping::isSurjective(const std::set<RoomID>& allRooms) const {
    std::set<RoomID> assignedRooms;
    
    for (const auto& [faculty, room] : mappings) {
        assignedRooms.insert(room);
    }
    
    return assignedRooms == allRooms;
}

bool FacultyRoomMapping::isBijective(const std::set<RoomID>& allRooms) const {
    if (!isSurjective(allRooms)) return false;
    
    // Check injectivity
    std::set<RoomID> assignedRooms;
    for (const auto& [faculty, room] : mappings) {
        if (assignedRooms.find(room) != assignedRooms.end()) {
            return false;
        }
        assignedRooms.insert(room);
    }
    
    return true;
}

void FacultyRoomMapping::display() const {
    std::cout << "Faculty → Room Mapping:\n";
    for (const auto& [faculty, room] : mappings) {
        std::cout << "  " << faculty << " → " << room << std::endl;
    }
}
