#pragma once

#include "../include/employee.h"
#include <memory>

class Criterion {
public:
    virtual ~Criterion() = default;
    virtual bool check_record(std::weak_ptr<Employee>) const = 0;
};

class DepartmentCriterion: public Criterion {
    std::string department;
public:
    DepartmentCriterion(const std::string&);
    bool check_record(std::weak_ptr<Employee>) const override;
};

class AllCriterion: public Criterion {
public:
    bool check_record(std::weak_ptr<Employee>) const override;
};
