#include <iostream>
#include <string>
#include <fstream>
#include <sstream>

using namespace std;

class Employee {
protected:
    string n;
    int i;
    double s;
public:
    Employee(string a = "", int b = 0, double c = 0) {
        n = a;
        i = b;
        s = c;
    }
    virtual double getSalary() {
        return s;
    }
    string getName() {
        return n;
    }
    int getId() {
        return i;
    }
    void setSalary(double x) {
        s = x;
    }
};

class Manager : public Employee {
private:
    string d;
public:
    Manager(string a, int b, double c, string dep) :Employee(a, b, c) {
        d = dep;
    }
    double getSalary() {
        return s * 1.1;
    }
    string getDepartment() {
        return d;
    }
};

bool isValidEmployeeData(const string& n, int i, double s) {
    if (n.size() == 0) {
        return false;
    }
    if (i <= 0) {
        return false;
    }
    if (s < 0) {
        return false;
    }
    return true;
}

void saveToFile(Employee e[], int sz, const string& fn) {
    ofstream f(fn);
    for (int k = 0; k < sz; k++) {
        if (e[k].getId() != 0) {
            f << e[k].getId() << " " << e[k].getName() << " " << e[k].getSalary() << "\n";
        }
    }
    f.close();
}

Employee findEmployeeWithHighestSalary(const string& fn) {
    ifstream f(fn);
    string line;
    int id;
    string name;
    double sal;

    Employee best;
    double mx = -1;

    while (getline(f, line)) {
        istringstream ss(line);
        ss >> id >> name >> sal;
        if (sal > mx) {
            mx = sal;
            best = Employee(name, id, sal);
        }
    }

    f.close();
    return best;
}

int main() {
    Employee arr[5] = {
        Employee(),
        Employee(),
        Employee(),
        Employee(),
        Employee()
    };

    string n;
    int i;
    double s;
    int c = 0;

    for (int k = 0; k < 3; k++) {
        cin >> n >> i >> s;
        if (isValidEmployeeData(n, i, s)) {
            arr[c] = Employee(n, i, s);
            c++;
        }
        else {
            cout << "bad data\n";
        }
    }

    for (int k = 0; k < 5; k++) {
        if (arr[k].getId() != 0) {
            cout << "ID: " << arr[k].getId() << ", Name: " << arr[k].getName() << ", Salary: " << arr[k].getSalary() << "\n";
        }
    }

    saveToFile(arr, 5, "employees.txt");

    Employee* p[4];
    p[0] = new Employee("Ivan", 1, 30000);
    p[1] = new Employee("Petr", 2, 35000);
    p[2] = new Manager("Anna", 3, 40000, "IT");
    p[3] = new Manager("Olga", 4, 50000, "HR");

    for (int k = 0; k < 4; k++) {
        cout << p[k]->getSalary() << "\n";
    }

    for (int k = 0; k < 4; k++) {
        delete p[k];
    }

    Employee best = findEmployeeWithHighestSalary("employees.txt");
    cout << "MAX -> ID: " << best.getId() << ", Name: " << best.getName() << ", Salary: " << best.getSalary() << "\n";

    return 0;
}
