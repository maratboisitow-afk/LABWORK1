#include <iostream>
#include <fstream>
#include <string>

int main() {
    setlocale(LC_ALL, "Russian");
    std::cout << "=== ЧТЕНИЕ ТЕКСТОВОГО ФАЙЛА ===" << std::endl;

    // Открытие файла для чтения
    std::ifstream file("input.txt");

    // Проверка успешности открытия
    if (!file.is_open()) {
        std::cerr << "Ошибка: файл input.txt не найден" << std::endl;
        std::cerr << "Создайте файл и добавьте в него текст" << std::endl;
        return 1;
    }

    std::cout << "\n--- Содержимое файла ---" << std::endl;

    // Чтение файла построчно
    std::string line;
    int lineNumber = 1;

    while (std::getline(file, line)) {
        std::cout << lineNumber << ": " << line << std::endl;
        lineNumber++;
    }

    std::cout << "\n--- Статистика ---" << std::endl;
    std::cout << "Прочитано строк: " << (lineNumber - 1) << std::endl;

    // Закрытие файла
    file.close();

    // Повторное открытие для подсчета слов
    file.open("input.txt");
    std::string word;
    int wordCount = 0;

    while (file >> word) {
        wordCount++;
    }

    std::cout << "Количество слов: " << wordCount << std::endl;

    file.close();

    return 0;
}