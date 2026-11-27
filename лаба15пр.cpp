#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <algorithm>
#include <cmath>

using namespace std;

struct Worker {
    string name;        
    string department;  
    double salary;      
    double avg_salary;  
};


const int N = 8; 

bool lessByAvgSalary(const Worker& a, const Worker& b) {
    return a.avg_salary > b.avg_salary;
}

void inputData(Worker arr[], int size);
void calculateAvg(Worker arr[], int size);
void printTable(const Worker arr[], int size);
void findMaxAvgSalary(const Worker arr[], int size); // (а)
void printByDepartment(const Worker arr[], int size, const string& dept); // (б)
void countHighEarners(const Worker arr[], int size); // (в)
void printAvgSalaryByDept(const Worker arr[], int size); // (г)
void sortByAvgSalary(Worker arr[], int size);

void inputData(Worker arr[], int size) {
    for (int i = 0; i < size; i++) {
        cout << "Сотрудник #" << i + 1 << ":" << endl;
        cout << " Фамилия: ";
        cin >> arr[i].name;
        cout << " Отдел: ";
        cin >> arr[i].department;
        cout << " Зарплата за 3 месяца: ";
        cin >> arr[i].salary;
    }
}

void calculateAvg(Worker arr[], int size) {
    for (int i = 0; i < size; i++) {
        arr[i].avg_salary = arr[i].salary / 3.0;
    }
}

void printTable(const Worker arr[], int size) {
    cout << "\n" << setfill('-') << setw(60) << "-" << setfill(' ') << endl;
    cout << left << setw(15) << "Фамилия"
        << setw(15) << "Отдел"
        << setw(15) << "Зарплата(3м)"
        << setw(15) << "Средняя" << endl;
    cout << setfill('-') << setw(60) << "-" << setfill(' ') << endl;

    for (int i = 0; i < size; i++) {
        cout << left << setw(15) << arr[i].name
            << setw(15) << arr[i].department
            << setw(15) << fixed << setprecision(2) << arr[i].salary
            << setw(15) << arr[i].avg_salary << endl;
    }
    cout << setfill('-') << setw(60) << "-" << setfill(' ') << endl;
}

void findMaxAvgSalary(const Worker arr[], int size) {
    int maxIdx = 0;
    for (int i = 1; i < size; i++) {
        if (arr[i].avg_salary > arr[maxIdx].avg_salary) {
            maxIdx = i;
        }
    }
    cout << "а) Сотрудник с наибольшей средней зарплатой: "
        << arr[maxIdx].name << " (" << arr[maxIdx].avg_salary << ")" << endl;
}

void printByDepartment(const Worker arr[], int size, const string& dept) {
    cout << "б) Сотрудники отдела '" << dept << "':" << endl;
    bool found = false;
    for (int i = 0; i < size; i++) {
        if (arr[i].department == dept) {
            cout << "   - " << arr[i].name << " (Средняя: " << arr[i].avg_salary << ")" << endl;
            found = true;
        }
    }
    if (!found) cout << "   Сотрудники не найдены." << endl;
}

void countHighEarners(const Worker arr[], int size) {
    int count = 0;
    for (int i = 0; i < size; i++) {
        double monthly = arr[i].salary / 3.0;
        if (monthly >= 40000.0) {
            count++;
        }
    }
    cout << "в) Количество сотрудников с месячной зарплатой >= 40000: " << count << endl;
}

void printAvgSalaryByDept(const Worker arr[], int size) {
    cout << "г) Средняя зарплата по отделам:" << endl;

    string depts[N];
    double sums[N];
    int counts[N];
    int uniqueCount = 0;

    for (int i = 0; i < size; i++) {
        int foundIdx = -1;
        for (int j = 0; j < uniqueCount; j++) {
            if (depts[j] == arr[i].department) {
                foundIdx = j;
                break;
            }
        }

        if (foundIdx != -1) {
            sums[foundIdx] += arr[i].avg_salary;
            counts[foundIdx]++;
        }
        else {
            depts[uniqueCount] = arr[i].department;
            sums[uniqueCount] = arr[i].avg_salary;
            counts[uniqueCount] = 1;
            uniqueCount++;
        }
    }

    for (int i = 0; i < uniqueCount; i++) {
        cout << "   Отдел " << depts[i] << ": "
            << sums[i] / counts[i] << endl;
    }
}

void sortByAvgSalary(Worker arr[], int size) {
    sort(arr, arr + size, lessByAvgSalary);
}

int main() {
    setlocale(LC_ALL, "Russian");

    Worker workers[N];

    cout << "--- Ввод данных ---" << endl;
    inputData(workers, N);
    calculateAvg(workers, N);
    printTable(workers, N);

    cout << "\n--- Обработка ---" << endl;

    findMaxAvgSalary(workers, N);

    string targetDept;
    cout << "\nВведите название отдела для поиска: ";
    cin >> targetDept; 
    printByDepartment(workers, N, targetDept);

    countHighEarners(workers, N);

    printAvgSalaryByDept(workers, N);

    cout << "\n--- Сортировка ---" << endl;
    sortByAvgSalary(workers, N);
    cout << "Отсортировано по средней зарплате (по убыванию):" << endl;
    printTable(workers, N);

    return 0;
}


