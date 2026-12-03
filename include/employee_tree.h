#pragma once

#include <memory>
#include "../include/employee.h"

struct Node;

class EmployeeTree {
    Node root;
    unsigned int size;
public:
    EmployeeTree();
    EmployeeTree(const EmployeeTree&) = delete;
    EmployeeTree& operator=(const EmployeeTree&) = delete;
    EmployeeTree(EmployeeTree&&);
    EmployeeTree& operator=(EmployeeTree&&);
    ~EmployeeTree();
    unsigned int height() const;
    unsigned int size() const;
    bool add(const Employee&);
    std::weak_ptr<Employee> search(uint64_t salary);
    
};