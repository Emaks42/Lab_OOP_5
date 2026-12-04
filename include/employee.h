#pragma once

#include <ostream>
#include <istream>
#include <cmath>
#include <string>
#include <cstdint>

class Employee {
    std::string name_;
    std::string department_;
    uint64_t salary_;
    static uint64_t alive_objects_count;
public:
    Employee(const std::string&, const std::string&, uint64_t);
    const std::string& name() const;
    const std::string& department() const;
    uint64_t salary() const;
    bool operator==(const Employee&) const;
    static uint64_t get_alive_count();
    ~Employee();
    friend bool operator<(const Employee&, const Employee&);
};