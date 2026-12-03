#pragma once

#include "../include/employee.h"
#include <memory>

class EmployeeTreeSample {
    std::unique_ptr<std::weak_ptr<Employee>> data;
    std::size_t size;
    std::size_t capacity;
public:
    EmployeeTreeSample();
    EmployeeTreeSample(const EmployeeTreeSample&);
    EmployeeTreeSample(EmployeeTreeSample&&);
    EmployeeTreeSample& operator=(EmployeeTreeSample);
    std::weak_ptr<Employee> operator[](std::size_t);
    bool add(std::weak_ptr<Employee>);
};