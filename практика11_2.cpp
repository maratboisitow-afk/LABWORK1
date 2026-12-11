#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
#include <ctime>

int main() {
    std::cout << "=== ЗАПИСЬ В ТЕКСТОВЫЙ ФАЙЛ ===" << std::endl;

    // Открытие файла для записи (режим перезаписи)
    std::ofstream file("output.txt");

    if (!file.is_open()) {
        std::cerr << "Ошибка: не удалось создать файл" << std::endl;
        return 1;
    }

    // Запись заголовка
    file << "========================================" << std::endl;
    file << "           ОТЧЕТ О РАБОТЕ              " << std::endl;
    file << "========================================" << std::endl;
    file << std::endl;

    // Запись текущей даты и времени
    std::time_t now = std::time(nullptr);
    file << "Дата создания: " << std::ctime(&now);
    file << std::endl;

    // Ввод данных пользователем
    std::string name;
    int age;
    double salary;

    std::cout << "Введите имя: ";
    std::getline(std::cin, name);

    std::cout << "Введите возраст: ";
    std::cin >> age;

    std::cout << "Введите зарплату: ";
    std::cin >> salary;

    // Запись данных в файл
    file << "--- Данные пользователя ---" << std::endl;
    file << "Имя:      " << name << std::endl;
    file << "Возраст:  " << age << " лет" << std::endl;
    file << std::fixed << std::setprecision(2);
    file << "Зарплата: " << salary << " руб." << std::endl;
    file << std::endl;

    // Запись таблицы с расчетами
    file << "--- Прогноз на 5 лет ---" << std::endl;
    file << std::setw(5) << "Год" << std::setw(15) << "Зарплата" << std::endl;
    file << "--------------------" << std::endl;

    double currentSalary = salary;
    for (int year = 1; year <= 5; year++) {
        currentSalary *= 1.1;  // Рост 10% в год
        file << std::setw(5) << year << std::setw(15) << currentSalary << std::endl;
    }

    file << std::endl;
    file << "========================================" << std::endl;

    file.close();

    std::cout << "\nДанные успешно записаны в файл output.txt" << std::endl;

    // Демонстрация режима дополнения
    std::ofstream logFile("output.txt", std::ios::app);
    logFile << "\n[Дополнение] Запись добавлена в конец файла" << std::endl;
    logFile.close();

    std::cout << "Дополнительная запись добавлена в файл" << std::endl;

    return 0;
}
