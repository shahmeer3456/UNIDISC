#include "../include/RelationsModule.h"

// Template implementations for RelationsModule

template<typename T>
void RelationsModule<T>::addPair(const T& a, const T& b) {
    relation.insert({a, b});
    domain.insert(a);
    codomain.insert(b);
}

template<typename T>
void RelationsModule<T>::removePair(const T& a, const T& b) {
    relation.erase({a, b});
}

template<typename T>
void RelationsModule<T>::setRelation(const std::set<std::pair<T, T>>& rel) {
    relation = rel;
    for (const auto& [a, b] : rel) {
        domain.insert(a);
        codomain.insert(b);
    }
}

template<typename T>
void RelationsModule<T>::clear() {
    relation.clear();
    domain.clear();
    codomain.clear();
}

template<typename T>
std::set<T> RelationsModule<T>::getDomain() const {
    std::set<T> result;
    for (const auto& [a, b] : relation) {
        result.insert(a);
    }
    return result;
}

template<typename T>
std::set<T> RelationsModule<T>::getCodomain() const {
    std::set<T> result;
    for (const auto& [a, b] : relation) {
        result.insert(b);
    }
    return result;
}

template<typename T>
std::set<T> RelationsModule<T>::getRange() const {
    return getCodomain();
}

template<typename T>
bool RelationsModule<T>::isReflexive() const {
    std::set<T> elements = getDomain();
    std::set<T> coElements = getCodomain();
    elements.insert(coElements.begin(), coElements.end());
    
    for (const auto& elem : elements) {
        if (relation.find({elem, elem}) == relation.end()) {
            return false;
        }
    }
    return true;
}

template<typename T>
bool RelationsModule<T>::isSymmetric() const {
    for (const auto& [a, b] : relation) {
        if (relation.find({b, a}) == relation.end()) {
            return false;
        }
    }
    return true;
}

template<typename T>
bool RelationsModule<T>::isAntisymmetric() const {
    for (const auto& [a, b] : relation) {
        if (a != b && relation.find({b, a}) != relation.end()) {
            return false;
        }
    }
    return true;
}

template<typename T>
bool RelationsModule<T>::isTransitive() const {
    for (const auto& [a, b] : relation) {
        for (const auto& [c, d] : relation) {
            if (b == c && relation.find({a, d}) == relation.end()) {
                return false;
            }
        }
    }
    return true;
}

template<typename T>
bool RelationsModule<T>::isEquivalenceRelation() const {
    return isReflexive() && isSymmetric() && isTransitive();
}

template<typename T>
bool RelationsModule<T>::isPartialOrder() const {
    return isReflexive() && isAntisymmetric() && isTransitive();
}

template<typename T>
bool RelationsModule<T>::contains(const T& a, const T& b) const {
    return relation.find({a, b}) != relation.end();
}

template<typename T>
std::set<T> RelationsModule<T>::getRelatedElements(const T& element) const {
    std::set<T> result;
    for (const auto& [a, b] : relation) {
        if (a == element) {
            result.insert(b);
        }
    }
    return result;
}

template<typename T>
void RelationsModule<T>::display() const {
    std::cout << relationName << " = { ";
    bool first = true;
    for (const auto& [a, b] : relation) {
        if (!first) std::cout << ", ";
        std::cout << "(" << a << ", " << b << ")";
        first = false;
    }
    std::cout << " }" << std::endl;
}

template<typename T>
void RelationsModule<T>::displayProperties() const {
    std::cout << "Properties of " << relationName << ":" << std::endl;
    std::cout << "  Reflexive: " << (isReflexive() ? "Yes" : "No") << std::endl;
    std::cout << "  Symmetric: " << (isSymmetric() ? "Yes" : "No") << std::endl;
    std::cout << "  Antisymmetric: " << (isAntisymmetric() ? "Yes" : "No") << std::endl;
    std::cout << "  Transitive: " << (isTransitive() ? "Yes" : "No") << std::endl;
    std::cout << "  Equivalence Relation: " << (isEquivalenceRelation() ? "Yes" : "No") << std::endl;
    std::cout << "  Partial Order: " << (isPartialOrder() ? "Yes" : "No") << std::endl;
}

// Explicit template instantiations
template class RelationsModule<std::string>;
template class RelationsModule<int>;

// Specialized relation implementations
void StudentCourseRelation::enrollStudent(const StudentID& student, const CourseID& course) {
    relation.addPair(student, course);
}

void StudentCourseRelation::unenrollStudent(const StudentID& student, const CourseID& course) {
    relation.removePair(student, course);
}

std::set<CourseID> StudentCourseRelation::getStudentCourses(const StudentID& student) const {
    return relation.getRelatedElements(student);
}

std::set<StudentID> StudentCourseRelation::getCourseStudents(const CourseID& course) const {
    std::set<StudentID> result;
    for (const auto& pair : relation.getPairs()) {
        if (pair.second == course) {
            result.insert(pair.first);
        }
    }
    return result;
}

void FacultyCourseRelation::assignFaculty(const FacultyID& faculty, const CourseID& course) {
    relation.addPair(faculty, course);
}

void FacultyCourseRelation::removeFaculty(const FacultyID& faculty, const CourseID& course) {
    relation.removePair(faculty, course);
}

std::set<CourseID> FacultyCourseRelation::getFacultyCourses(const FacultyID& faculty) const {
    return relation.getRelatedElements(faculty);
}

FacultyID FacultyCourseRelation::getCourseFaculty(const CourseID& course) const {
    for (const auto& pair : relation.getPairs()) {
        if (pair.second == course) {
            return pair.first;
        }
    }
    return "";
}

void CourseRoomRelation::assignRoom(const CourseID& course, const RoomID& room) {
    relation.addPair(course, room);
}

void CourseRoomRelation::removeRoom(const CourseID& course, const RoomID& room) {
    relation.removePair(course, room);
}

std::set<RoomID> CourseRoomRelation::getCourseRooms(const CourseID& course) const {
    return relation.getRelatedElements(course);
}

std::set<CourseID> CourseRoomRelation::getRoomCourses(const RoomID& room) const {
    std::set<CourseID> courses;
    for (const auto& pair : relation.getPairs()) {
        if (pair.second == room) {
            courses.insert(pair.first);
        }
    }
    return courses;
}
