#include <iostream>

// По значению — не изменяет оригинал
void doubleByValue(int x) {
    x *= 2;
    std::cout << "  Внутри функции: " << x << std::endl;
}

// По ссылке — изменяет оригинал
void doubleByReference(int& x) {
    x *= 2;
    std::cout << "  Внутри функции: " << x << std::endl;
}

// Обмен значений
void swap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

int main() {
    int num = 10;

    std::cout << "=== Передача по значению ===" << std::endl;
    std::cout << "До вызова: " << num << std::endl;
    doubleByValue(num);
    std::cout << "После вызова: " << num << std::endl;

    std::cout << "\n=== Передача по ссылке ===" << std::endl;
    std::cout << "До вызова: " << num << std::endl;
    doubleByReference(num);
    std::cout << "После вызова: " << num << std::endl;

    std::cout << "\n=== Обмен значений ===" << std::endl;
    int a = 5, b = 10;
    std::cout << "До: a = " << a << ", b = " << b << std::endl;
    swap(a, b);
    std::cout << "После: a = " << a << ", b = " << b << std::endl;

    return 0;
}