#include "../include/employee_tree.h"

struct Node {
    std::shared_ptr<Employee> data;
    std::unique_ptr<Node> l;
    std::unique_ptr<Node> r;
    unsigned int h;
};