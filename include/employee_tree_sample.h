#pragma once

#include "../include/employee.h"
#include <memory>

class EmployeeTreeSample {
    std::unique_ptr<std::weak_ptr<Employee>[]> data;
    std::size_t size_;
    std::size_t capacity_;
public:
    EmployeeTreeSample();
    EmployeeTreeSample(const EmployeeTreeSample&);
    EmployeeTreeSample(EmployeeTreeSample&&) noexcept;
    EmployeeTreeSample& operator=(EmployeeTreeSample);
    void swap(EmployeeTreeSample&);
    Employee operator[](std::size_t) const;
    Employee& operator[](std::size_t);
    void add(std::weak_ptr<Employee>);
    inline std::size_t size() const {return size_;}
};