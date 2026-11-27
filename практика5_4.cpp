#include <iostream>
#include <string>
#include <regex>
#include <vector>


bool validateClassNumber(const std::string& classNum) {
    std::regex pattern(R"(^(?:[1-9]|1[0-1])(?:[А-Г])?$)");
    return std::regex_match(classNum, pattern);
}

bool validateFullName(const std::string& fullName) {
    std::regex pattern(R"(^[А-ЯЁ][а-яё]+\s+[А-ЯЁ][а-яё]+\s+[А-ЯЁ][а-яё]+$)");
    return std::regex_match(fullName, pattern);
}

bool validateBenefit(const std::string& benefit) {
    std::regex pattern(R"(^(Нет|Многодетные|Инвалиды|Малоимущие|Сироты)$)", std::regex::icase);
    return std::regex_match(benefit, pattern);
}

void printError(const std::string& fieldName, const std::string& errorMsg) {
    std::cout << "[ОШИБКА] " << fieldName << ": " << errorMsg << std::endl;
}

int main() {

    std::cout << "=== ВАЛИДАТОР ДАННЫХ: ШКОЛЬНАЯ СТОЛОВАЯ ===" << std::endl;

    int choice;
    do {
        std::cout << "\nВыберите действие:" << std::endl;
        std::cout << "1. Проверить номер класса" << std::endl;
        std::cout << "2. Проверить ФИО ученика" << std::endl;
        std::cout << "3. Проверить льготу" << std::endl;
        std::cout << "4. Проверить все данные (комплексно)" << std::endl;
        std::cout << "0. Выход" << std::endl;
        std::cout << "Ваш выбор: ";

        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(10000, '\n');
            std::cout << "Некорректный ввод. Пожалуйста, введите число." << std::endl;
            continue;
        }
        std::cin.ignore(); 

        std::string input;

        switch (choice) {
        case 1:
            std::cout << "Введите номер класса (например, 5А): ";
            std::getline(std::cin, input);
            if (validateClassNumber(input)) {
                std::cout << "УСПЕХ: Номер класса корректен." << std::endl;
            }
            else {
                printError("Номер класса", "Неверный формат. Ожидается число 1-11 и, возможно, буква А-Г (например: 5, 9Б, 11А).");
            }
            break;

        case 2:
            std::cout << "Введите ФИО ученика (например, Иванов Иван Иванович): ";
            std::getline(std::cin, input);
            if (validateFullName(input)) {
                std::cout << "УСПЕХ: ФИО корректно." << std::endl;
            }
            else {
                printError("ФИО", "Неверный формат. Ожидается 3 слова с заглавной буквы (Фамилия Имя Отчество).");
            }
            break;

        case 3:
            std::cout << "Введите льготу (Нет, Многодетные, Инвалиды, Малоимущие, Сироты): ";
            std::getline(std::cin, input);
            if (validateBenefit(input)) {
                std::cout << "УСПЕХ: Льгота корректна." << std::endl;
            }
            else {
                printError("Льгота", "Неверное значение. Допустимо: Нет, Многодетные, Инвалиды, Малоимущие, Сироты.");
            }
            break;

        case 4:
            std::cout << "--- Комплексная проверка ---" << std::endl;
            {
                std::string cls, name, ben;

                std::cout << "1. Номер класса: ";
                std::getline(std::cin, cls);
                std::cout << "2. ФИО: ";
                std::getline(std::cin, name);
                std::cout << "3. Льгота: ";
                std::getline(std::cin, ben);

                bool isValid = true;

                if (!validateClassNumber(cls)) {
                    printError("Класс", "Некорректный номер.");
                    isValid = false;
                }
                if (!validateFullName(name)) {
                    printError("ФИО", "Некорректный формат ФИО.");
                    isValid = false;
                }
                if (!validateBenefit(ben)) {
                    printError("Льгота", "Некорректное значение льготы.");
                    isValid = false;
                }

                if (isValid) {
                    std::cout << "\n[РЕЗУЛЬТАТ] Все данные прошли валидацию успешно!" << std::endl;
                    std::cout << "Класс: " << cls << " | Ученик: " << name << " | Льгота: " << ben << std::endl;
                }
                else {
                    std::cout << "\n[РЕЗУЛЬТАТ] Найдены ошибки во вводе данных." << std::endl;
                }
            }
            break;

        case 0:
            std::cout << "Выход из программы." << std::endl;
            break;

        default:
            std::cout << "Неверный пункт меню." << std::endl;
        }

    } while (choice != 0);

    return 0;
}