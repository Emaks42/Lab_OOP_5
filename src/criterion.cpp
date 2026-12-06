#include "../include/criterion.h"

DepartmentCriterion::DepartmentCriterion(const std::string& dep): department(dep) {}

bool DepartmentCriterion::check_record(std::weak_ptr<Employee> record) const {
    if (record.expired()) {
        return false;
    }
    auto rec = record.lock();
    return rec->department() == department;
}

bool AllCriterion::check_record(std::weak_ptr<Employee> record) const {
    if (record.expired()) {
        return false;
    }
    return true;
}