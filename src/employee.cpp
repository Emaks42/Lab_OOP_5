#include "../include/employee.h"

Employee::Employee(const std::string& _name, const std::string& _department, uint64_t _salary): name_(_name), department_(_department), salary_(_salary) {
    alive_objects_count++;
}

const std::string& Employee::name() const { return name_;}

const std::string& Employee::department() const { return department_;}

uint64_t Employee::salary() const { return salary_;}

bool Employee::operator<(const Employee& other) {
    return salary_ < other.salary_;
}

bool Employee::operator==(const Employee& other) {
    return salary_ == other.salary_ && department_ == other.department_ && name_ == other.name_;
}

uint64_t Employee::get_alive_count() const {
    return alive_objects_count;
}

Employee::~Employee() {
    alive_objects_count--;
}