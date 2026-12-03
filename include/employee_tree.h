#pragma once

#include <memory>
#include "../include/employee.h"
#include "../include/employee_tree_sample.h"
#include "../include/criterion.h"

struct Node;

class EmployeeTree {
    Node root;
    std::size_t size_;
public:
    EmployeeTree();
    EmployeeTree(const EmployeeTree&) = delete;
    EmployeeTree& operator=(const EmployeeTree&) = delete;
    EmployeeTree(EmployeeTree&&) noexcept;
    EmployeeTree& operator=(EmployeeTree&&) noexcept;
    ~EmployeeTree();
    inline std::size_t height() const;
    inline std::size_t size() const;
    bool add(const Employee&);
    std::weak_ptr<Employee> search(const Employee&) const;
    EmployeeTreeSample select(const Criterion&) const;
};