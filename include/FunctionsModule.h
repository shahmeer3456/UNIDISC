#ifndef FUNCTIONS_MODULE_H
#define FUNCTIONS_MODULE_H

#include "Common.h"

// Module 7: Functions Module (20 marks)
template<typename Domain, typename Codomain>
class FunctionsModule {
private:
    std::map<Domain, Codomain> functionMap;
    std::set<Domain> domain;
    std::set<Codomain> codomain;
    std::string functionName;
    
public:
    FunctionsModule(const std::string& name = "f") : functionName(name) {}
    
    // Function definition
    void setMapping(const Domain& x, const Codomain& y);
    void removeMapping(const Domain& x);
    void clear();
    
    // Domain and codomain setup
    void setDomain(const std::set<Domain>& d) { domain = d; }
    void setCodomain(const std::set<Codomain>& c) { codomain = c; }
    
    // Function evaluation
    bool isDefined(const Domain& x) const;
    Codomain evaluate(const Domain& x) const;
    std::set<Domain> preimage(const Codomain& y) const;
    std::set<Codomain> image(const std::set<Domain>& subset) const;
    
    // Function properties
    bool isWellDefined() const;
    bool isInjective() const;  // One-to-one
    bool isSurjective() const; // Onto
    bool isBijective() const;  // Both injective and surjective
    
    // Composition
    template<typename NewCodomain>
    FunctionsModule<Domain, NewCodomain> compose(
        const FunctionsModule<Codomain, NewCodomain>& g
    ) const;
    
    // Inverse (only if bijective)
    FunctionsModule<Codomain, Domain> inverse() const;
    bool hasInverse() const { return isBijective(); }
    
    // Range
    std::set<Codomain> getRange() const;
    
    // Display
    void display() const;
    void displayProperties() const;
    std::string getName() const { return functionName; }
    
    // Get all mappings
    const std::map<Domain, Codomain>& getMappings() const { return functionMap; }
};

// Specialized functions for university management
class StudentCourseMapping {
private:
    std::map<StudentID, std::set<CourseID>> mappings;
    
public:
    void assignCourse(const StudentID& student, const CourseID& course);
    void removeCourse(const StudentID& student, const CourseID& course);
    std::set<CourseID> getStudentCourses(const StudentID& student) const;
    void display() const;
};

class CourseFacultyMapping {
private:
    std::map<CourseID, FacultyID> mappings;
    
public:
    void assignFaculty(const CourseID& course, const FacultyID& faculty);
    void removeFaculty(const CourseID& course);
    FacultyID getFaculty(const CourseID& course) const;
    
    // Verify injectivity: each course has exactly one faculty
    bool isInjective() const;
    
    // Get all courses taught by a faculty
    std::set<CourseID> getFacultyCourses(const FacultyID& faculty) const;
    
    void display() const;
};

class FacultyRoomMapping {
private:
    std::map<FacultyID, RoomID> mappings;
    
public:
    void assignRoom(const FacultyID& faculty, const RoomID& room);
    void removeRoom(const FacultyID& faculty);
    RoomID getRoom(const FacultyID& faculty) const;
    
    bool isSurjective(const std::set<RoomID>& allRooms) const;
    bool isBijective(const std::set<RoomID>& allRooms) const;
    
    void display() const;
};

#endif // FUNCTIONS_MODULE_H
