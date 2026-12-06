#include "../include/employee_tree.h"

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
    if (data_ < (*cur.data)) {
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
    } else if ((*cur.data) < data_) {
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

Employee rm_r_l_node(Node& prev, Node& cur, bool initial = false) {
    Employee sav;
    if (cur.l == nullptr) {
        sav = *cur.data.get();
        prev.l = std::move(initial ? cur.r : cur.l);
    } else {
        sav = rm_r_l_node(cur, *cur.l);
    }
    prev.h = std::max(get_h(prev.r), get_h(prev.l)) + 1;
    return sav;
}

bool remove_node(Node& cur, Node& prev, const Employee& data_) {
    if (data_ < (*cur.data)) {
        if (cur.l == nullptr) {
            return false;
        } else {
            bool res = remove_node(*cur.l, cur, data_);
            cur.h = std::max(get_h(cur.r), get_h(cur.l)) + 1;
            return res;
        }
    } else if ((*cur.data) < data_) {
        if (cur.r == nullptr) {
            return false;
        } else {
            bool res = remove_node(*cur.r, cur, data_);
            cur.h = std::max(get_h(cur.r), get_h(cur.l)) + 1;
            return res;
        }
    }
    if (cur.l && cur.r) {
        Employee found = rm_r_l_node(cur, *cur.r, true);
        *cur.data.get() = found;
    } else if (cur.l) {
        if (*(*prev.l).data.get() == *cur.data.get()) {
            prev.l = std::move(cur.l);
        } else {
            prev.r = std::move(cur.l);
        }
    } else if (cur.r) {
        if (*(*prev.l).data.get() == *cur.data.get()) {
            prev.l = std::move(cur.r);
        } else {
            prev.r = std::move(cur.r);
        }
    } else {
        if (*(*prev.l).data.get() == *cur.data.get()) {
            prev.l = nullptr;
        } else {
            prev.r = nullptr;
        }
    }
    return true;
}

bool EmployeeTree::remove(const Employee& data_) {
    if (size_ == 0) {
        return false;
    }
    if (*root.data.get() == data_) {
        if (size_ == 1) {
            root = {nullptr, nullptr, nullptr, 0};
            size_ = 0;
            return true;
        }
        if (root.l && root.r) {
            root.data = std::make_shared<Employee>(rm_r_l_node(root, *root.r, true));
        } else if (root.l) {
            root = std::move(*root.l);
        } else if (root.r) {
            root = std::move(*root.r);
        }
        size_ -= 1;
        root.h = std::max(get_h(root.r), get_h(root.l)) + 1;
        return true;
    }
    Node pre_ = {nullptr, nullptr, nullptr, 0};
    bool res = remove_node(root, pre_, data_);
    size_ -= res;
    return res;
}

std::weak_ptr<Employee> search_node(const Node& cur, const Employee& target) {
    if ((*cur.data) == target) {
        return std::weak_ptr<Employee>(cur.data);
    } else if (target < (*cur.data)) {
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

void node_select(const Node& cur, EmployeeTreeSample& sample, const Criterion& crit, bool reverse) {
    if (!reverse ? cur.l : cur.r) {
        node_select((*(!reverse ? cur.l : cur.r)), sample, crit, reverse);
    }
    if (crit.check_record(cur.data)) {
        sample.add(cur.data);
    }
    if (!reverse ? cur.r : cur.l) {
        node_select((*(!reverse ? cur.r : cur.l)), sample, crit, reverse);
    }
}

EmployeeTreeSample EmployeeTree::select(const Criterion& crit, bool reverse) const {
    if (size_ == 0) {
        return {};
    }
    EmployeeTreeSample result = EmployeeTreeSample();
    node_select(root, result, crit, reverse);
    return result;
}

EmployeeTree::~EmployeeTree() {
    root = {nullptr, nullptr, nullptr, 0};
    size_ = 0;
}