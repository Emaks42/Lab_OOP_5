#include <gtest/gtest.h>
#include "../include/employee.h"
#include "../include/employee_tree.h"
#include "../include/employee_tree_sample.h"
#include "../include/criterion.h"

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

TEST(EmployeeTreeCreationTests, EmployeeTreeCreationTestCountCleaning)
{
    {
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    t.add(e1);
    }
    ASSERT_TRUE(Employee::get_alive_count() == 0);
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

TEST(EmployeeTreeSearchTests, EmployeeTreeSearchTestBase)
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

TEST(EmployeeTreeSearchTests, EmployeeTreeSearchTestNoexist)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    Employee e2 = Employee("testi1", "payments", 105);
    ASSERT_TRUE(t.add(e1));
    auto res = t.search(e2);
    ASSERT_TRUE(res.expired());
    ASSERT_TRUE(res.lock() == nullptr);
}

TEST(EmployeeTreeSearchTests, EmployeeTreeSearchTestDelete)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments", 104);
    ASSERT_TRUE(t.add(e1));
    auto res = t.search(e1);
    ASSERT_TRUE(t.remove(e1));
    ASSERT_TRUE(res.expired());
    ASSERT_TRUE(res.lock() == nullptr);
}

TEST(EmployeeTreeRemoveTests, EmployeeTreeRemoveTestBase)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    ASSERT_TRUE(t.remove(e3));
    ASSERT_TRUE(t.height() == 2);
    ASSERT_TRUE(t.size() == 2);
    ASSERT_TRUE(Employee::get_alive_count() == 5);
}

TEST(EmployeeTreeRemoveTests, EmployeeTreeRemoveTestRoot)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    ASSERT_TRUE(t.remove(e1));
    ASSERT_TRUE(t.height() == 2);
    ASSERT_TRUE(t.size() == 2);
    ASSERT_TRUE(Employee::get_alive_count() == 5);
}

TEST(EmployeeTreeRemoveTests, EmployeeTreeRemoveTestTwoChilds)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 106);
    Employee e3 = Employee("testi1", "payments2", 102);
    Employee e4 = Employee("testi1", "payments2", 101);
    Employee e5 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    ASSERT_TRUE(t.add(e4));
    ASSERT_TRUE(t.add(e5));
    ASSERT_TRUE(t.remove(e3));
    ASSERT_TRUE(t.height() == 3);
    ASSERT_TRUE(t.size() == 4);
    ASSERT_TRUE(Employee::get_alive_count() == 9);
}

TEST(EmployeeTreeRemoveTests, EmployeeTreeRemoveTestNoexist)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.size() == 2);
    ASSERT_TRUE(!t.remove(e3));
    ASSERT_TRUE(t.height() == 2);
    ASSERT_TRUE(t.size() == 2);
}

TEST(EmployeeTreeSamplingTests, EmployeeTreeSamplingTestBase)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    DepartmentCriterion d{"payments1"};
    EmployeeTreeSample res = t.select(d, false);
    ASSERT_TRUE(res.size() == 2);
    ASSERT_TRUE(res[0] == e1);
    ASSERT_TRUE(res[1] == e2);
}

TEST(EmployeeTreeSamplingTests, EmployeeTreeSamplingTestReverse)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    ASSERT_TRUE(t.size() == 3);
    ASSERT_TRUE(t.height() == 2);
    DepartmentCriterion d{"payments1"};
    EmployeeTreeSample res = t.select(d, true);
    ASSERT_TRUE(res.size() == 2);
    ASSERT_TRUE(res[0] == e2);
    ASSERT_TRUE(res[1] == e1);
    ASSERT_TRUE(t.size() == 3);
    ASSERT_TRUE(t.height() == 2);
}

TEST(EmployeeTreeSamplingTests, EmployeeTreeSamplingTestNoexist)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    DepartmentCriterion d{"payments3"};
    EmployeeTreeSample res = t.select(d, true);
    ASSERT_TRUE(res.size() == 0);
}

TEST(EmployeeTreeSamplingTests, EmployeeTreeSamplingTestDelete)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    DepartmentCriterion d{"payments1"};
    EmployeeTreeSample res = t.select(d, false);
    ASSERT_TRUE(t.remove(e2));
    EXPECT_THROW(res[1], std::invalid_argument);
}

TEST(EmployeeTreeSampleTests, EmployeeTreeSampleTestCopy)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    DepartmentCriterion d{"payments1"};
    EmployeeTreeSample res = t.select(d, false);
    EmployeeTreeSample res_copy(res);
    ASSERT_TRUE(res_copy.size() == 2);
    ASSERT_TRUE(res_copy[0] == e1);
    ASSERT_TRUE(res_copy[1] == e2);
}

TEST(EmployeeTreeSampleTests, EmployeeTreeSampleTestMove)
{
    EmployeeTree t;
    Employee e1 = Employee("testi1", "payments1", 104);
    Employee e2 = Employee("testi1", "payments1", 105);
    Employee e3 = Employee("testi1", "payments2", 103);
    ASSERT_TRUE(t.add(e1));
    ASSERT_TRUE(t.add(e2));
    ASSERT_TRUE(t.add(e3));
    DepartmentCriterion d{"payments1"};
    EmployeeTreeSample res = t.select(d, false);
    EmployeeTreeSample res_move(std::move(res));
    ASSERT_TRUE(res_move.size() == 2);
    ASSERT_TRUE(res_move[0] == e1);
    ASSERT_TRUE(res_move[1] == e2);
    ASSERT_TRUE(res.size() == 0);
}