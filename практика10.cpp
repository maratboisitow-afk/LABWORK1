#include <iostream>
#include <vector>
#include <string>
#include <algorithm>
#include <cmath>
#include <chrono>
#include <random>
#include <iomanip>

using namespace std;
using namespace std::chrono;

struct Dish {
    int id;                 // Идентификатор
    string name;            // Название блюда
    double price;           // Стоимость
    double proteins;        // Белки
    double fats;            // Жиры
    double carbs;           // Углеводы
    double calories;        // Калорийность
};

double TARGET_PROTEINS = 100.0; // Целевое значение белков на неделю
double TARGET_FATS = 80.0;      // Целевое значение жиров на неделю
double TARGET_CARBS = 300.0;    // Целевое значение углеводов на неделю
double BUDGET = 1500.0;         // Бюджет на неделю (руб.)
int NUM_DAYS = 7;               // Количество блюд в меню

vector<Dish> generateDishes(int n) {
    vector<Dish> dishes;
    mt19937 gen(42); 
    uniform_real_distribution<> priceDist(50.0, 300.0);
    uniform_real_distribution<> protDist(5.0, 30.0);
    uniform_real_distribution<> fatDist(2.0, 20.0);
    uniform_real_distribution<> carbDist(10.0, 60.0);

    for (int i = 0; i < n; ++i) {
        double p = protDist(gen);
        double f = fatDist(gen);
        double c = carbDist(gen);
        double cal = p * 4 + f * 9 + c * 4;
        dishes.push_back({ i, "Блюдо_" + to_string(i), priceDist(gen), p, f, c, cal });
    }
    return dishes;
}

double evaluateSolution(const vector<Dish>& selected) {
    double p = 0, f = 0, c = 0;
    for (const auto& d : selected) {
        p += d.proteins;
        f += d.fats;
        c += d.carbs;
    }
    double devP = abs(p - TARGET_PROTEINS);
    double devF = abs(f - TARGET_FATS);
    double devC = abs(c - TARGET_CARBS);
    return devP + devF + devC;
}

vector<Dish> solveGreedy(vector<Dish> dishes, double budget) {
    sort(dishes.begin(), dishes.end(), [](const Dish& a, const Dish& b) {
        double valA = a.price / (a.proteins + a.fats + a.carbs);
        double valB = b.price / (b.proteins + b.fats + b.carbs);
        return valA < valB;
        });

    vector<Dish> result;
    double currentBudget = 0;

    for (const auto& d : dishes) {
        if (result.size() >= NUM_DAYS) break; 
        if (currentBudget + d.price <= budget) {
            result.push_back(d);
            currentBudget += d.price;
        }
    }
    return result;
}
vector<Dish> bestBruteForce;
double bestDeviation = 1e9;

void bruteForce(const vector<Dish>& dishes, int index, vector<Dish>& current, double currentBudget) {
    if (current.size() == NUM_DAYS) {
        double dev = evaluateSolution(current);
        if (dev < bestDeviation) {
            bestDeviation = dev;
            bestBruteForce = current;
        }
        return;
    }

    if (index >= dishes.size()) return;

    if (current.size() + (dishes.size() - index) < NUM_DAYS) return;

    if (currentBudget + dishes[index].price <= BUDGET) {
        current.push_back(dishes[index]);
        bruteForce(dishes, index + 1, current, currentBudget + dishes[index].price);
        current.pop_back(); 

    bruteForce(dishes, index + 1, current, currentBudget);
}

vector<Dish> solveBruteForce(vector<Dish> dishes) {
    bestBruteForce.clear();
    bestDeviation = 1e9;
    vector<Dish> current;
    bruteForce(dishes, 0, current, 0.0);
    return bestBruteForce;
}

void printResult(const string& algorithmName, const vector<Dish>& res, double durationMs) {
    double cost = 0, p = 0, f = 0, c = 0;
    for (const auto& d : res) {
        cost += d.price;
        p += d.proteins;
        f += d.fats;
        c += d.carbs;
    }
    double dev = evaluateSolution(res);

    cout << "=== " << algorithmName << " ===" << endl;
    cout << fixed << setprecision(2);
    cout << "Время выполнения: " << durationMs << " мс" << endl;
    cout << "Количество блюд в меню: " << res.size() << endl;
    cout << "Итоговая стоимость: " << cost << " руб. (из " << BUDGET << " руб.)" << endl;
    cout << "Суммарные нутриенты (Б/Ж/У): " << p << " / " << f << " / " << c << " г" << endl;
    cout << "Целевые нутриенты (Б/Ж/У): " << TARGET_PROTEINS << " / " << TARGET_FATS << " / " << TARGET_CARBS << " г" << endl;
    cout << "Суммарное отклонение от нормы: " << dev << endl;
    cout << endl;
}

int main() {
    setlocale(LC_ALL, "Russian"); 
    int N = 37;
    int nGreedy = 100 + (N % 40) * 10;
    int nBruteForce = 10 + (N % 10);

    cout << "Вариант: " << N << endl;
    cout << "Количество элементов для жадного алгоритма: " << nGreedy << endl;
    cout << "Количество элементов для полного перебора: " << nBruteForce << endl << endl;

    // Генерация данных
    vector<Dish> dishesGreedy = generateDishes(nGreedy);
    vector<Dish> dishesBrute = generateDishes(nBruteForce);

    // Замер времени Жадного алгоритма
    auto start = high_resolution_clock::now();
    vector<Dish> resGreedy = solveGreedy(dishesGreedy, BUDGET);
    auto stop = high_resolution_clock::now();
    auto durationGreedy = duration_cast<microseconds>(stop - start).count() / 1000.0;

    // Замер времени Полного перебора
    start = high_resolution_clock::now();
    vector<Dish> resBrute = solveBruteForce(dishesBrute);
    stop = high_resolution_clock::now();
    auto durationBrute = duration_cast<microseconds>(stop - start).count() / 1000.0;

    // Вывод результатов
    printResult("Жадный алгоритм", resGreedy, durationGreedy);
    printResult("Полный перебор", resBrute, durationBrute);

    // Оценка точности жадного алгоритма
    double greedyDev = evaluateSolution(resGreedy);
    double bruteDev = evaluateSolution(resBrute);

    double accuracy = (bruteDev / greedyDev) * 100.0;

    cout << "Точность жадного алгоритма относительно полного перебора: "
        << fixed << setprecision(2) << accuracy << "%" << endl;

    return 0;
}