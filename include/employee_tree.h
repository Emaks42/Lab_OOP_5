#pragma once

#include <memory>
#include <algorithm>
#include "../include/employee.h"
#include "../include/employee_tree_sample.h"
#include "../include/criterion.h"

struct Node {
    std::shared_ptr<Employee> data;
    std::unique_ptr<Node> l;
    std::unique_ptr<Node> r;
    std::size_t h;
};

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
    inline std::size_t height() const {return root.h;}
    inline std::size_t size() const {return size_;}
    bool add(const Employee&);
    bool remove(const Employee&);
    std::weak_ptr<Employee> search(const Employee&) const;
    EmployeeTreeSample select(const Criterion&, bool) const;
};