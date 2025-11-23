#ifndef RELATIONS_MODULE_H
#define RELATIONS_MODULE_H

#include "Common.h"

// Module 6: Relations Module (20 marks)
template<typename T>
class RelationsModule {
private:
    // Binary relation stored as set of pairs
    std::set<std::pair<T, T>> relation;
    std::set<T> domain;
    std::set<T> codomain;
    std::string relationName;
    
public:
    RelationsModule(const std::string& name = "R") : relationName(name) {}
    
    // Relation construction
    void addPair(const T& a, const T& b);
    void removePair(const T& a, const T& b);
    void setRelation(const std::set<std::pair<T, T>>& rel);
    void clear();
    
    // Domain and codomain
    void setDomain(const std::set<T>& d) { domain = d; }
    void setCodomain(const std::set<T>& c) { codomain = c; }
    std::set<T> getDomain() const;
    std::set<T> getCodomain() const;
    std::set<T> getRange() const;
    const std::set<std::pair<T, T>>& getPairs() const { return relation; }
    
    // Relation properties
    bool isReflexive() const;
    bool isSymmetric() const;
    bool isAntisymmetric() const;
    bool isTransitive() const;
    bool isEquivalenceRelation() const;
    bool isPartialOrder() const;
    bool isTotalOrder() const;
    
    // Relation operations
    RelationsModule<T> composition(const RelationsModule<T>& other) const;
    RelationsModule<T> inverse() const;
    RelationsModule<T> reflexiveClosure() const;
    RelationsModule<T> symmetricClosure() const;
    RelationsModule<T> transitiveClosure() const;
    
    // Equivalence classes (if equivalence relation)
    std::vector<std::set<T>> getEquivalenceClasses() const;
    
    // Partial order operations
    std::set<T> getMinimalElements() const;
    std::set<T> getMaximalElements() const;
    bool hasLeastElement() const;
    bool hasGreatestElement() const;
    
    // Query operations
    bool contains(const T& a, const T& b) const;
    std::set<T> getRelatedElements(const T& element) const;
    
    // Matrix representation
    std::vector<std::vector<int>> toMatrix() const;
    void fromMatrix(const std::vector<std::vector<int>>& matrix, const std::vector<T>& elements);
    
    // Display
    void display() const;
    void displayProperties() const;
    std::string getName() const { return relationName; }
};

// Specialized relations for university entities
class StudentCourseRelation {
private:
    RelationsModule<std::string> relation;
    
public:
    StudentCourseRelation() : relation("Student-Course") {}
    
    void enrollStudent(const StudentID& student, const CourseID& course);
    void unenrollStudent(const StudentID& student, const CourseID& course);
    std::set<CourseID> getStudentCourses(const StudentID& student) const;
    std::set<StudentID> getCourseStudents(const CourseID& course) const;
    void display() const { relation.display(); }
};

class FacultyCourseRelation {
private:
    RelationsModule<std::string> relation;
    
public:
    FacultyCourseRelation() : relation("Faculty-Course") {}
    
    void assignFaculty(const FacultyID& faculty, const CourseID& course);
    void removeFaculty(const FacultyID& faculty, const CourseID& course);
    std::set<CourseID> getFacultyCourses(const FacultyID& faculty) const;
    FacultyID getCourseFaculty(const CourseID& course) const;
    void display() const { relation.display(); }
};

class CourseRoomRelation {
private:
    RelationsModule<std::string> relation;
    
public:
    CourseRoomRelation() : relation("Course-Room") {}
    
    void assignRoom(const CourseID& course, const RoomID& room);
    void removeRoom(const CourseID& course, const RoomID& room);
    std::set<RoomID> getCourseRooms(const CourseID& course) const;
    std::set<CourseID> getRoomCourses(const RoomID& room) const;
    void display() const { relation.display(); }
};

#endif // RELATIONS_MODULE_H
