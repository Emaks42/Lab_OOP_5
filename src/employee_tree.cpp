#include "../include/employee_tree.h"
#include <iostream>

EmployeeTree::EmployeeTree(): size_(0) {
    root = Node{nullptr, nullptr, nullptr, 0};
}

EmployeeTree::EmployeeTree(EmployeeTree&& other) noexcept {
    if (other.root.l == root.l && other.root.r == root.r && (*(other.root.data)) == (*(root.data))) {
        return;
    }
    root.l = std::move(other.root.l);
    root.r = std::move(other.root.r);
    root.data = std::move(other.root.data);
    root.h = other.root.h;
    other.root.h = 0;
    size_ = other.size_;
    other.size_ = 0;
}

EmployeeTree& EmployeeTree::operator=(EmployeeTree&& other) noexcept {
    if (other.root.l == root.l && other.root.r == root.r && (*(other.root.data)) == (*(root.data))) {
        return *this;
    }
    root.l = std::move(other.root.l);
    root.r = std::move(other.root.r);
    root.data = std::move(other.root.data);
    root.h = other.root.h;
    other.root.h = 0;
    size_ = other.size_;
    other.size_ = 0;
    return *this;
}

uint64_t get_h(std::unique_ptr<Node>& n) {
    return n != nullptr ? n.get()->h : 0;
}

bool add_node(Node& cur, const Employee& data_) {
    if ((*cur.data) < data_) {
        if (cur.l == nullptr) {
            Node new_node = {nullptr, nullptr, nullptr, 1};
            auto new_data = std::make_shared<Employee>(data_);
            new_node.data = std::move(new_data);
            cur.l = std::make_unique<Node>(std::move(new_node));
            cur.h = std::max(get_h(cur.r), get_h(cur.l)) + 1;
            return true;
        } else {
            bool res = add_node(*cur.l, data_);
            cur.h = std::max(get_h(cur.r), get_h(cur.l)) + 1;
            return res;
        }
    } else if (data_ < (*cur.data)) {
        if (cur.r == nullptr) {
            Node new_node = {nullptr, nullptr, nullptr, 1};
            auto new_data = std::make_shared<Employee>(data_);
            new_node.data = std::move(new_data);
            cur.r = std::make_unique<Node>(std::move(new_node));
            cur.h = std::max(get_h(cur.r), get_h(cur.l)) + 1;
            return true;
        } else {
            bool res = add_node(*cur.r, data_);
            cur.h = std::max(get_h(cur.r), get_h(cur.l)) + 1;
            return res;
        }
    }
    return false;
}

bool EmployeeTree::add(const Employee& data_) {
    if (size_ == 0) {
        auto new_data = std::make_shared<Employee>(data_);
        root.data = std::move(new_data);
        size_++;
        root.h += 1;
        return true;
    }
    bool res = add_node(root, data_);
    size_ += res;
    return res;
}

std::weak_ptr<Employee> search_node(const Node& cur, const Employee& target) {
    if ((*cur.data) == target) {
        return std::weak_ptr<Employee>(cur.data);
    } else if ((*cur.data) < target) {
        if (cur.l == nullptr) {
            return {};
        }
        return search_node((*cur.l), target);
    } else {
        if (cur.r == nullptr) {
            return {};
        }
        return search_node((*cur.r), target);
    }
}

std::weak_ptr<Employee> EmployeeTree::search(const Employee& target) const {
    if (size_ == 0) {
        return {};
    }
    std::weak_ptr<Employee> res = search_node(root, target);
    return res;
}

void node_select(const Node& cur, EmployeeTreeSample& sample, const Criterion& crit) {
    if (crit.check_record(cur.data)) {
        sample.add(cur.data);
    }
    if (cur.l) {
        node_select((*cur.l), sample, crit);
    }
    if (cur.r) {
        node_select((*cur.r), sample, crit);
    }
}

EmployeeTreeSample EmployeeTree::select(const Criterion& crit) const {
    if (size_ == 0) {
        return {};
    }
    EmployeeTreeSample result = EmployeeTreeSample();
    node_select(root, result, crit);
    return result;
}

EmployeeTree::~EmployeeTree() {
    root = {nullptr, nullptr, nullptr, 0};
    size_ = 0;
}