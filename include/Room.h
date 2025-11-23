#ifndef ROOM_H
#define ROOM_H

#include "Common.h"

class Room {
private:
    RoomID id;
    std::string building;
    int capacity;
    std::string type; // "Lecture", "Lab", "Seminar"
    std::set<CourseID> scheduledCourses;
    
public:
    Room(const RoomID& id, const std::string& building, int capacity, const std::string& type = "Lecture");
    
    // Getters
    RoomID getID() const { return id; }
    std::string getBuilding() const { return building; }
    int getCapacity() const { return capacity; }
    std::string getType() const { return type; }
    const std::set<CourseID>& getScheduledCourses() const { return scheduledCourses; }
    
    // Scheduling
    bool scheduleCourse(const CourseID& courseId);
    bool removeCourse(const CourseID& courseId);
    bool hasCapacityFor(int students) const { return students <= capacity; }
    
    // Display
    void display() const;
    
    // Comparison operators
    bool operator<(const Room& other) const { return id < other.id; }
    bool operator==(const Room& other) const { return id == other.id; }
};

#endif // ROOM_H
