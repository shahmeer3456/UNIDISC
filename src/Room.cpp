#include "../include/Room.h"

Room::Room(const RoomID& id, const std::string& building, int capacity, const std::string& type)
    : id(id), building(building), capacity(capacity), type(type) {}

bool Room::scheduleCourse(const CourseID& courseId) {
    return scheduledCourses.insert(courseId).second;
}

bool Room::removeCourse(const CourseID& courseId) {
    return scheduledCourses.erase(courseId) > 0;
}

void Room::display() const {
    std::cout << "Room ID: " << id << std::endl;
    std::cout << "Building: " << building << std::endl;
    std::cout << "Capacity: " << capacity << std::endl;
    std::cout << "Type: " << type << std::endl;
    
    std::cout << "Scheduled Courses: ";
    if (scheduledCourses.empty()) {
        std::cout << "None";
    } else {
        for (const auto& course : scheduledCourses) {
            std::cout << course << " ";
        }
    }
    std::cout << std::endl;
}
