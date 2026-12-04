#include <gtest/gtest.h>
#include "../include/employee.h"
#include "../include/employee_tree.h"
#include "../include/employee_tree_sample.h"
#include "../include/criterion.h"
#include <iostream>

TEST(EmployeeCreationTests, EmployeeCreationTestBase)
{
    Employee e = Employee("testi", "payments", 102);
    ASSERT_TRUE(e.name() == "testi");
    ASSERT_TRUE(e.department() == "payments");
    ASSERT_TRUE(e.salary() == 102);
}

TEST(EmployeeComparsionTests, EmployeeComparsionTestBase)
{
    Employee e1 = Employee("testi", "payments", 102);
    Employee e2 = Employee("testi", "payments", 104);
    ASSERT_TRUE(e1 < e2);
}

TEST(EmployeeComparsionTests, EmployeeComparsionTestEq)
{
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi2", "payments", 104);
    ASSERT_TRUE(e1 == e2);
}

TEST(EmployeeComparsionTests, EmployeeComparsionTestConsistency)
{
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi2", "payments", 104);
    ASSERT_TRUE((e1 == e2) == (!(e1 < e2) && !(e2 < e1)));
}

TEST(EmployeeCountTests, EmployeeCountTestBase)
{
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi2", "payments", 104);
    ASSERT_TRUE(Employee::get_alive_count() == 2);
}

TEST(EmployeeCountTests, EmployeeCountTestDeletion)
{
    Employee e1 = Employee("testi1", "payments", 104);
    {
    Employee e2 = Employee("testi2", "payments", 104);
    ASSERT_TRUE(Employee::get_alive_count() == 2);
    }
    ASSERT_TRUE(Employee::get_alive_count() == 1);
}

TEST(EmployeeTreeCreationTests, EmployeeTreeCreationTestBase)
{
    EmployeeTree t;
    ASSERT_TRUE(t.height() == 0);
    ASSERT_TRUE(t.size() == 0);
}

TEST(EmployeeTreeAddTests, EmployeeTreeAddTestBase)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    t.add(e1);
    ASSERT_TRUE(t.height() == 1);
    ASSERT_TRUE(t.size() == 1);
}

TEST(EmployeeTreeAddTests, EmployeeTreeAddTestManyObjects)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi2", "payments", 105);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.height() == 2);
    ASSERT_TRUE(t.size() == 2);
    Employee e3 = Employee("testi3", "payments", 107);
    ASSERT_TRUE(t.add(e3));
    ASSERT_TRUE(t.height() == 3);
    ASSERT_TRUE(t.size() == 3);
}

TEST(EmployeeTreeAddTests, EmployeeTreeAddTestDuplicate)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi2", "payments", 104);
    ASSERT_TRUE(t.add(e1));
    ASSERT_FALSE(t.add(e2));
    ASSERT_TRUE(t.height() == 1);
    ASSERT_TRUE(t.size() == 1);
}

TEST(EmployeeTreeSearchTests, EmployeeTreeAddTestBase)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.height() == 1);
    ASSERT_TRUE(t.size() == 1);
    auto res = t.search(e1);
    ASSERT_TRUE(!res.expired());
    ASSERT_TRUE(res.lock().get()->salary() == 104);
    ASSERT_TRUE(res.lock().get()->name() == "testi1");
}

TEST(EmployeeTreeSearchTests, EmployeeTreeAddTestNoexist)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi1", "payments", 105);
    ASSERT_TRUE(t.add(e1));
    auto res = t.search(e2);
    ASSERT_TRUE(res.expired());
    ASSERT_TRUE(res.lock() == nullptr);
}