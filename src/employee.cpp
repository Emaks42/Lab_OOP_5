#include "../include/employee.h"

uint64_t Employee::alive_objects_count = 0;

Employee::Employee() {
    alive_objects_count++;
    name_ = "";
    department_ = "";
    salary_ = 0;
}

Employee::Employee(const std::string& _name, const std::string& _department, uint64_t _salary): name_(_name), department_(_department), salary_(_salary) {
    alive_objects_count++;
}

Employee::Employee(const Employee& other) {
    if (other == *this) {
        return;
    }
    name_ = other.name_;
    department_ = other.department_;
    salary_ = other.salary_;
    alive_objects_count++;
}

Employee::Employee(Employee&& other) noexcept {
    if (other == *this) {
        return;
    }
    name_ = other.name_;
    department_ = other.department_;
    salary_ = other.salary_;
    alive_objects_count++;
    other.name_ = "";
    other.department_ = "";
    other.salary_ = 0;
}

const std::string& Employee::name() const { return name_;}

const std::string& Employee::department() const { return department_;}

uint64_t Employee::salary() const { return salary_;}

bool operator<(const Employee& e1, const Employee& e2) {
    return e1.salary_ < e2.salary_;
}

bool Employee::operator==(const Employee& other) const {
    return !((*this) < other) && !(other < (*this));
}

uint64_t Employee::get_alive_count() {
    return alive_objects_count;
}

Employee::~Employee() {
    alive_objects_count--;
}