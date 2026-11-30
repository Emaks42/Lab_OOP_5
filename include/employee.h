#pragma once

#include <ostream>
#include <istream>
#include <cmath>
#include <string>

class Employee {
    std::string name;
    std::string department;
    uint64_t salary;
    static uint64_t alive_objects_count;
public:
    const std::string& name() const;
    const std::string& department() const;
    uint64_t salary() const;
    bool operator<(const Employee&);
    bool operator==(const Employee&);
};