#include "../include/UniversitySystem.h"

UniversitySystem::UniversitySystem(const std::string& name)
    : initialized(false), universityName(name) {
    consistencyChecker.setStudents(&students);
    consistencyChecker.setCourses(&courses);
    consistencyChecker.setFaculty(&faculty);
    consistencyChecker.setRooms(&rooms);
}

UniversitySystem::~UniversitySystem() {
    for (auto& [id, student] : students) delete student;
    for (auto& [id, course] : courses) delete course;
    for (auto& [id, fac] : faculty) delete fac;
    for (auto& [id, room] : rooms) delete room;
}

void UniversitySystem::addStudent(const StudentID& id, const std::string& name, int semester) {
    Student* student = new Student(id, name, semester);
    students[id] = student;
    groupManager.addStudent(student);
}

void UniversitySystem::addCourse(const CourseID& id, const std::string& name, int credits, int capacity) {
    Course* course = new Course(id, name, credits, capacity);
    courses[id] = course;
    courseScheduler.addCourse(course);
    inductionVerifier.addCourse(course);
}

void UniversitySystem::addFaculty(const FacultyID& id, const std::string& name, const std::string& dept) {
    Faculty* fac = new Faculty(id, name, dept);
    faculty[id] = fac;
}

void UniversitySystem::addRoom(const RoomID& id, const std::string& building, int capacity, const std::string& type) {
    Room* room = new Room(id, building, capacity, type);
    rooms[id] = room;
}

Student* UniversitySystem::getStudent(const StudentID& id) {
    auto it = students.find(id);
    return (it != students.end()) ? it->second : nullptr;
}

Course* UniversitySystem::getCourse(const CourseID& id) {
    auto it = courses.find(id);
    return (it != courses.end()) ? it->second : nullptr;
}

Faculty* UniversitySystem::getFaculty(const FacultyID& id) {
    auto it = faculty.find(id);
    return (it != faculty.end()) ? it->second : nullptr;
}

Room* UniversitySystem::getRoom(const RoomID& id) {
    auto it = rooms.find(id);
    return (it != rooms.end()) ? it->second : nullptr;
}

// Delete methods
bool UniversitySystem::deleteStudent(const StudentID& id) {
    auto it = students.find(id);
    if (it != students.end()) {
        Student* student = it->second;
        for (const auto& courseId : student->getEnrolledCourses()) {
            if (Course* course = getCourse(courseId)) {
                course->dropStudent(id);
            }
            studentCourseRel.unenrollStudent(id, courseId);
        }
        delete student;
        students.erase(it);
        return true;
    }
    return false;
}

bool UniversitySystem::deleteCourse(const CourseID& id) {
    auto it = courses.find(id);
    if (it != courses.end()) {
        // Remove course from student enrollments and completions
        for (auto& [studentId, student] : students) {
            if (student->isEnrolled(id)) {
                student->dropCourse(id);
            }
            student->removeCompletedCourse(id);
            studentCourseRel.unenrollStudent(studentId, id);
        }

        // Remove course from faculty assignments and mappings
        for (auto& [facultyId, fac] : faculty) {
            if (fac->getAssignedCourses().count(id)) {
                fac->removeCourse(id);
            }
        }
        FacultyID assignedFaculty = courseFacultyMap.getFaculty(id);
        if (!assignedFaculty.empty()) {
            facultyCourseRel.removeFaculty(assignedFaculty, id);
        }
        courseFacultyMap.removeFaculty(id);

        // Remove course from room schedules
        for (auto& [roomId, room] : rooms) {
            if (room->removeCourse(id)) {
                courseRoomRel.removeRoom(id, roomId);
            }
        }

        delete it->second;
        courses.erase(it);
        return true;
    }
    return false;
}

bool UniversitySystem::deleteFaculty(const FacultyID& id) {
    auto it = faculty.find(id);
    if (it != faculty.end()) {
        Faculty* fac = it->second;
        std::vector<CourseID> assigned(fac->getAssignedCourses().begin(), fac->getAssignedCourses().end());
        for (const auto& courseId : assigned) {
            courseFacultyMap.removeFaculty(courseId);
            facultyCourseRel.removeFaculty(id, courseId);
        }
        delete fac;
        faculty.erase(it);
        return true;
    }
    return false;
}

bool UniversitySystem::deleteRoom(const RoomID& id) {
    auto it = rooms.find(id);
    if (it != rooms.end()) {
        Room* room = it->second;
        std::vector<CourseID> scheduled(room->getScheduledCourses().begin(), room->getScheduledCourses().end());
        for (const auto& courseId : scheduled) {
            courseRoomRel.removeRoom(courseId, id);
        }
        delete room;
        rooms.erase(it);
        return true;
    }
    return false;
}

bool UniversitySystem::enrollStudentInCourse(const StudentID& studentId, const CourseID& courseId) {
    Student* student = getStudent(studentId);
    Course* course = getCourse(courseId);
    
    if (!student || !course) return false;
    
    // Check prerequisites
    for (const auto& prereqId : course->getPrerequisites()) {
        if (!student->hasCompleted(prereqId)) {
            std::cout << "Error: Student hasn't completed prerequisite: " << prereqId << std::endl;
            return false;
        }
    }
    
    // Check capacity
    if (course->isFull()) {
        std::cout << "Error: Course is full" << std::endl;
        return false;
    }
    
    // Enroll
    if (student->enrollCourse(courseId) && course->enrollStudent(studentId)) {
        studentCourseRel.enrollStudent(studentId, courseId);
        return true;
    }
    
    return false;
}

bool UniversitySystem::dropEnrollment(const StudentID& studentId, const CourseID& courseId) {
    Student* student = getStudent(studentId);
    Course* course = getCourse(courseId);

    if (!student || !course) return false;

    if (student->dropCourse(courseId)) {
        course->dropStudent(studentId);
        studentCourseRel.unenrollStudent(studentId, courseId);
        return true;
    }
    return false;
}

bool UniversitySystem::markCourseCompleted(const StudentID& studentId, const CourseID& courseId) {
    Student* student = getStudent(studentId);
    Course* course = getCourse(courseId);

    if (!student || !course) return false;

    if (student->hasCompleted(courseId)) {
        return true;
    }

    if (student->isEnrolled(courseId)) {
        if (student->completeCourse(courseId)) {
            course->dropStudent(studentId);
            studentCourseRel.unenrollStudent(studentId, courseId);
            return true;
        }
        return false;
    }

    student->addCompletedCourseRecord(courseId);
    return true;
}

bool UniversitySystem::removeCompletionRecord(const StudentID& studentId, const CourseID& courseId) {
    Student* student = getStudent(studentId);
    if (!student) return false;
    return student->removeCompletedCourse(courseId);
}

bool UniversitySystem::assignFacultyToCourse(const FacultyID& facultyId, const CourseID& courseId) {
    Faculty* fac = getFaculty(facultyId);
    Course* course = getCourse(courseId);
    
    if (!fac || !course) return false;
    
    if (!fac->canTeachMore()) {
        std::cout << "Error: Faculty has reached maximum course load" << std::endl;
        return false;
    }
    
    if (fac->assignCourse(courseId)) {
        facultyCourseRel.assignFaculty(facultyId, courseId);
        courseFacultyMap.assignFaculty(courseId, facultyId);
        return true;
    }
    
    return false;
}

bool UniversitySystem::assignRoomToCourse(const CourseID& courseId, const RoomID& roomId) {
    Course* course = getCourse(courseId);
    Room* room = getRoom(roomId);
    
    if (!course || !room) return false;
    
    if (!room->hasCapacityFor(course->getEnrolledStudents().size())) {
        std::cout << "Error: Room capacity insufficient" << std::endl;
        return false;
    }
    
    if (room->scheduleCourse(courseId)) {
        courseRoomRel.assignRoom(courseId, roomId);
        return true;
    }
    
    return false;
}

void UniversitySystem::initializeSystem() {
    std::cout << "Initializing " << universityName << " Management System..." << std::endl;
    initialized = true;
}

void UniversitySystem::loadSampleData() {
    std::cout << "Loading sample data..." << std::endl;
    
    // Add courses with prerequisite chain
    addCourse("CS101", "Introduction to Programming", 3, 40);
    addCourse("CS102", "Data Structures", 3, 40);
    addCourse("CS201", "Algorithms", 3, 35);
    addCourse("CS301", "Advanced Algorithms", 3, 30);
    addCourse("MATH101", "Calculus I", 3, 50);
    addCourse("MATH201", "Calculus II", 3, 45);
    
    // Set prerequisites
    getCourse("CS102")->addPrerequisite("CS101");
    getCourse("CS201")->addPrerequisite("CS102");
    getCourse("CS301")->addPrerequisite("CS201");
    getCourse("MATH201")->addPrerequisite("MATH101");
    
    // Add students
    addStudent("S001", "Alice Johnson", 3);
    addStudent("S002", "Bob Smith", 3);
    addStudent("S003", "Charlie Brown", 2);
    addStudent("S004", "Diana Prince", 4);
    addStudent("S005", "Eve Wilson", 2);
    
    // Mark some courses as completed for students
    getStudent("S001")->completeCourse("CS101");
    getStudent("S001")->completeCourse("CS102");
    getStudent("S002")->completeCourse("CS101");
    
    // Add faculty
    addFaculty("F001", "Dr. Smith", "Computer Science");
    addFaculty("F002", "Dr. Johnson", "Computer Science");
    addFaculty("F003", "Dr. Williams", "Mathematics");
    
    // Add rooms
    addRoom("R101", "Building A", 50, "Lecture");
    addRoom("L201", "Building B", 25, "Lab");
    addRoom("R301", "Building C", 40, "Lecture");
    
    // Setup logic rules
    logicEngine.addProposition("prof_smith_teaches_cs101", "Prof. Smith teaches CS101", false);
    logicEngine.addProposition("lab_must_be_l201", "Lab must be L201", false);
    logicEngine.addRule("rule1", {"prof_smith_teaches_cs101"}, "lab_must_be_l201");
    
    std::cout << "Sample data loaded successfully!" << std::endl;
}

void UniversitySystem::runConsistencyCheck() {
    std::cout << "\nRunning consistency checks..." << std::endl;
    auto conflicts = consistencyChecker.runAllChecks();
    
    if (conflicts.empty()) {
        std::cout << "✓ No conflicts detected!" << std::endl;
    } else {
        std::cout << "⚠ Found " << conflicts.size() << " conflict(s)" << std::endl;
        consistencyChecker.displayConflicts();
    }
}

void UniversitySystem::displaySystemStatus() const {
    Utils::printHeader(universityName + " - SYSTEM STATUS");
    std::cout << "Students: " << students.size() << std::endl;
    std::cout << "Courses: " << courses.size() << std::endl;
    std::cout << "Faculty: " << faculty.size() << std::endl;
    std::cout << "Rooms: " << rooms.size() << std::endl;
    std::cout << "Status: " << (initialized ? "Initialized" : "Not Initialized") << std::endl;
}

void UniversitySystem::displayAllEntities() const {
    Utils::printHeader("ALL STUDENTS");
    for (const auto& [id, student] : students) {
        student->display();
        std::cout << std::endl;
    }
    
    Utils::printHeader("ALL COURSES");
    for (const auto& [id, course] : courses) {
        course->display();
        std::cout << std::endl;
    }
    
    Utils::printHeader("ALL FACULTY");
    for (const auto& [id, fac] : faculty) {
        fac->display();
        std::cout << std::endl;
    }
    
    Utils::printHeader("ALL ROOMS");
    for (const auto& [id, room] : rooms) {
        room->display();
        std::cout << std::endl;
    }
}

// File operations
bool UniversitySystem::saveAllData() {
    bool success = true;
    success &= fileHandler.saveStudents(students);
    success &= fileHandler.saveCourses(courses);
    success &= fileHandler.saveFaculty(faculty);
    success &= fileHandler.saveRooms(rooms);
    success &= fileHandler.saveEnrollments(students);
    success &= fileHandler.saveAssignments(faculty);
    return success;
}

bool UniversitySystem::loadAllData() {
    // Clear existing data
    for (auto& [id, student] : students) delete student;
    for (auto& [id, course] : courses) delete course;
    for (auto& [id, fac] : faculty) delete fac;
    for (auto& [id, room] : rooms) delete room;
    
    students.clear();
    courses.clear();
    faculty.clear();
    rooms.clear();

    courseScheduler = CourseScheduler();
    groupManager = StudentGroupManager();
    inductionVerifier = InductionVerifier();
    logicEngine = LogicEngine();
    proofVerifier = ProofVerifier();
    consistencyChecker.setStudents(nullptr);
    consistencyChecker.setCourses(nullptr);
    consistencyChecker.setFaculty(nullptr);
    consistencyChecker.setRooms(nullptr);
    consistencyChecker.clearConflicts();
    studentCourseRel = StudentCourseRelation();
    facultyCourseRel = FacultyCourseRelation();
    courseRoomRel = CourseRoomRelation();
    courseFacultyMap = CourseFacultyMapping();
    
    // Load from files
    bool success = true;
    success &= fileHandler.loadStudents(students);
    success &= fileHandler.loadCourses(courses);
    success &= fileHandler.loadFaculty(faculty);
    success &= fileHandler.loadRooms(rooms);
    success &= fileHandler.loadEnrollments(students, courses);
    success &= fileHandler.loadAssignments(faculty, courses);
    
    // Update modules with loaded data
    if (success) {
        for (auto& [id, student] : students) {
            groupManager.addStudent(student);
        }
        
        for (auto& [id, course] : courses) {
            courseScheduler.addCourse(course);
            inductionVerifier.addCourse(course);
        }

        // Rebuild student-course relations and enrollments
        for (auto& [studentId, student] : students) {
            for (const auto& courseId : student->getEnrolledCourses()) {
                studentCourseRel.enrollStudent(studentId, courseId);
                if (Course* course = getCourse(courseId)) {
                    course->addEnrollmentRecord(studentId);
                }
            }
        }

        // Rebuild faculty-course assignments
        for (auto& [facultyId, fac] : faculty) {
            for (const auto& courseId : fac->getAssignedCourses()) {
                facultyCourseRel.assignFaculty(facultyId, courseId);
                courseFacultyMap.assignFaculty(courseId, facultyId);
            }
        }

        consistencyChecker.setStudents(&students);
        consistencyChecker.setCourses(&courses);
        consistencyChecker.setFaculty(&faculty);
        consistencyChecker.setRooms(&rooms);
    }
    
    return success;
}

bool UniversitySystem::hasDataFiles() {
    return fileHandler.fileExists("data/students.csv") &&
           fileHandler.fileExists("data/courses.csv");
}
