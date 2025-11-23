#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <string>
#include <vector>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>
#include <memory>
#include <functional>
#include <sstream>
#include <stdexcept>
#include <chrono>
#include <iomanip>
#include <cmath>

// Type aliases for clarity
using StudentID = std::string;
using CourseID = std::string;
using FacultyID = std::string;
using RoomID = std::string;

// Forward declarations
class Student;
class Course;
class Faculty;
class Room;

// Utility functions
namespace Utils {
    inline std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\n\r");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\n\r");
        return str.substr(first, last - first + 1);
    }
    
    inline std::vector<std::string> split(const std::string& str, char delimiter) {
        std::vector<std::string> tokens;
        std::stringstream ss(str);
        std::string token;
        while (std::getline(ss, token, delimiter)) {
            tokens.push_back(trim(token));
        }
        return tokens;
    }
    
    inline void printLine(char ch = '=', int count = 80) {
        std::cout << std::string(count, ch) << std::endl;
    }
    
    inline void printHeader(const std::string& title) {
        printLine('=', 80);
        std::cout << "  " << title << std::endl;
        printLine('=', 80);
    }
}

#endif // COMMON_H
