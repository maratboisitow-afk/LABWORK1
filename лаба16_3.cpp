#include <iostream>
#include <string>

// Перегруженные функции print
void print(int x) {
    std::cout << "Целое число: " << x << std::endl;
}

void print(double x) {
    std::cout << "Вещественное число: " << x << std::endl;
}

void print(const std::string& s) {
    std::cout << "Строка: " << s << std::endl;
}

void print(char c) {
    std::cout << "Символ: " << c << " (код " << static_cast<int>(c) << ")" << std::endl;
}

// Перегруженные функции max
int max(int a, int b) {
    return (a > b) ? a : b;
}

double max(double a, double b) {
    return (a > b) ? a : b;
}

int max(int a, int b, int c) {
    return max(max(a, b), c);
}

int main() {
    // Тестирование функции print
    print(42);
    print(3.14159);
    print("Hello, World!");
    print('A');

    std::cout << std::endl;

    // Тестирование функции max
    std::cout << "max(5, 3) = " << max(5, 3) << std::endl;
    std::cout << "max(2.5, 7.1) = " << max(2.5, 7.1) << std::endl;
    std::cout << "max(4, 9, 2) = " << max(4, 9, 2) << std::endl;

    return 0;
}