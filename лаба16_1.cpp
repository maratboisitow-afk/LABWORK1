#include <iostream>
#include <cmath>

// Прототипы функций
int factorial(int n);
bool isPrime(int n);
double power(double base, int exp);

int main() {
    int num;
    std::cout << "Введите целое число: ";
    std::cin >> num;

    std::cout << num << "! = " << factorial(num) << std::endl;
    std::cout << num << " простое? " << (isPrime(num) ? "Да" : "Нет") << std::endl;

    double base;
    int exp;
    std::cout << "\nВведите основание и степень: ";
    std::cin >> base >> exp;
    std::cout << base << "^" << exp << " = " << power(base, exp) << std::endl;

    return 0;
}

// Вычисление факториала
int factorial(int n) {
    if (n <= 1) return 1;
    int result = 1;
    for (int i = 2; i <= n; i++) {
        result *= i;
    }
    return result;
}

// Проверка на простое число
bool isPrime(int n) {
    if (n < 2) return false;
    if (n == 2) return true;
    if (n % 2 == 0) return false;

    for (int i = 3; i <= sqrt(n); i += 2) {
        if (n % i == 0) return false;
    }
    return true;
}

// Возведение в степень
double power(double base, int exp) {
    if (exp == 0) return 1;

    double result = 1;
    int absExp = (exp < 0) ? -exp : exp;

    for (int i = 0; i < absExp; i++) {
        result *= base;
    }

    return (exp < 0) ? 1.0 / result : result;
}