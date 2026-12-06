#include <iostream>
#include <string>
#include "include/employee_tree.h"
#include "include/employee_tree_sample.h"

using namespace std;

int main() {
    EmployeeTree t;
    for (int i = 0; i < 10; ++i) {
        string s1 = "";
        s1 += 'a' + i;
        string s2 = "";
        s2 += 'z' - i / 4;
        Employee e{s1, s2, (10 - i) * i * 100 + i};
        t.add(e);
    }
    cout << "Создано дерево со следующим содержимым: " << endl;
    AllCriterion c;
    EmployeeTreeSample sa1 = t.select(c, false);
    for (int i = 0; i < sa1.size(); ++i) {
        cout << sa1[i].name() << " " << sa1[i].department() << " " << sa1[i].salary() << endl;
    }
    t.remove({"e", "y", 2404});
    cout << "Удален е: " << endl;
    for (int i = 0; i < sa1.size(); ++i) {
        try {
            cout << sa1[i].name() << " " << sa1[i].department() << " " << sa1[i].salary() << endl;
        } catch (std::invalid_argument) {
            cout << "Данные удалены" << endl;
        }
    }
    cout << "Выборка по department == z: " << endl;
    DepartmentCriterion c_{"z"};
    EmployeeTreeSample sa2 = t.select(c_, false);
    for (int i = 0; i < sa2.size(); ++i) {
        cout << sa2[i].name() << " " << sa2[i].department() << " " << sa2[i].salary() << endl;
    }
    return 0;
}