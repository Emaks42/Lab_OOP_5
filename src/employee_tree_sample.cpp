#include "../include/employee_tree_sample.h"

EmployeeTreeSample::EmployeeTreeSample(): data(nullptr), size_(0), capacity_(0) {}

EmployeeTreeSample::EmployeeTreeSample(const EmployeeTreeSample& other) {
    if (other.data == data) {
        return;
    }
    auto new_data = std::make_unique<std::weak_ptr<Employee>[]>(other.capacity_);
    for (std::size_t i{}; i < other.size_; ++i) {
        new_data.get()[i] = other.data.get()[i];
    }
    data = std::move(new_data);
    size_ = other.size_;
    capacity_ = other.capacity_;
}

EmployeeTreeSample::EmployeeTreeSample(EmployeeTreeSample&& other) noexcept {
    if (other.data == data) {
        return;
    }
    data = std::move(other.data);
    size_ = other.size_;
    capacity_ = other.capacity_;
    other.size_ = 0;
    other.capacity_ = 0;
}

void EmployeeTreeSample::swap(EmployeeTreeSample& other) {
    std::swap(data, other.data);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

EmployeeTreeSample& EmployeeTreeSample::operator=(EmployeeTreeSample other) {
    if (other.data == data) {
        return *this;
    }
    swap(other);
    return *this;
}

Employee EmployeeTreeSample::operator[](std::size_t pos) const {
    if (pos > size_) {
        throw std::out_of_range("Out of bounds in EmployeeTreeSample");
    }
    auto result = data.get()[pos].lock();
    if (result) {
        return *result;
    }
    throw std::invalid_argument("Weak ptr expired");
}

Employee& EmployeeTreeSample::operator[](std::size_t pos) {
    if (pos > size_) {
        throw std::out_of_range("Out of bounds in EmployeeTreeSample");
    }
    auto result = data.get()[pos].lock();
    if (result) {
        return *result;
    }
    throw std::invalid_argument("Weak ptr expired");
}

inline std::size_t EmployeeTreeSample::size() const {return size_;}

void EmployeeTreeSample::add(std::weak_ptr<Employee> value) {
    if (size_ == capacity_) {
        if (size_ == 0) {
            capacity_ = 1;
        } else {
            capacity_ *= 2;
        }
        auto new_data = std::make_unique<std::weak_ptr<Employee>[]>(capacity_);
        for (std::size_t i{}; i < size_; ++i) {
            new_data.get()[i] = data.get()[i];
        }
        data = std::move(new_data);
    }
    data.get()[size_] = value;
    size_++;
}