#include "../include/criterion.h"

DepartmentCriterion::DepartmentCriterion(const std::string& dep): department(dep) {}

bool DepartmentCriterion::check_record(std::weak_ptr<Employee> record) const {
    auto test = record.lock();
    if (test) {
        return false;
    }
    return test->department() == department;
}

bool AllCriterion::check_record(std::weak_ptr<Employee> record) const {
    if (record.lock()) {
        return false;
    }
    return true;
}