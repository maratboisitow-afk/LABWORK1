#include <iostream>
#include <string>
#include <iomanip>
#include <windows.h>


struct DateTime {
    int day;    // день месяца (1-31)
    int month;  // месяц (1-12)
    int year;   // год
    int hour;   // часы (0-23)
    int minute; // минуты (0-59)
};

struct DishId {
    std::string prefix; // префикс категории (например, "DISH", "SOUP")
    int number;         // числовой номер блюда
};

struct Nutrition {
    double calories; // калорийность, ккал
    double weight;   // вес порции, граммы
    double price;    // цена порции, рубли
};

struct Dish {
    DishId id;             // идентификатор блюда
    std::string name;      // название блюда
    DateTime cookedAt;     // дата/время приготовления
    Nutrition nutrition;   // калорийность, вес, цена
};


std::string dateTimeToString(const DateTime& dt) {
    std::string result;
    if (dt.day < 10) result += "0";
    result += std::to_string(dt.day) + ".";
    if (dt.month < 10) result += "0";
    result += std::to_string(dt.month) + "." + std::to_string(dt.year) + " ";
    if (dt.hour < 10) result += "0";
    result += std::to_string(dt.hour) + ":";
    if (dt.minute < 10) result += "0";
    result += std::to_string(dt.minute);
    return result;
}

std::string idToString(const DishId& id) {
    return id.prefix + "-" + std::to_string(id.number);
}

std::string nutritionToString(const Nutrition& n) {
    std::string result = "Ккал: " + std::to_string(static_cast<int>(n.calories))
        + " | Вес: " + std::to_string(static_cast<int>(n.weight)) + " г"
        + " | Цена: " + std::to_string(n.price).substr(0, 4) + " руб.";
    return result;
}

void printDish(const Dish& d) {
    std::cout << idToString(d.id) << " \"" << d.name << "\""
        << " | Приготовлено: " << dateTimeToString(d.cookedAt)
        << " | " << nutritionToString(d.nutrition) << std::endl;
}


void applyDiscount(Dish& d, double percent) {
    d.nutrition.price *= (1.0 - percent / 100.0);
}


bool lessByCalories(const Dish& a, const Dish& b) {
    return a.nutrition.calories < b.nutrition.calories;
}


void sortByCalories(Dish dishes[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (lessByCalories(dishes[j + 1], dishes[j])) {
                Dish temp = dishes[j];
                dishes[j] = dishes[j + 1];
                dishes[j + 1] = temp;
            }
        }
    }
}


int main() {

    setlocale(LC_ALL, "Russian");

    std::cout << "Школьная столовая: демонстрация структур" << std::endl;

    // --- Способы инициализации структур ---
    std::cout << "\n Способы инициализации" << std::endl;

    // 1. Агрегатная инициализация {...}
    DateTime dt1 = { 15, 9, 2025, 8, 30 };

    // 2. Инициализация фигурными скобками без знака =
    DateTime dt2{ 16, 9, 2025, 12, 0 };

    // 3. Нулевая инициализация
    DateTime dt3 = {};

    // 4. Заполнение полей по одному
    DateTime dt4;
    dt4.day = 17;
    dt4.month = 9;
    dt4.year = 2025;
    dt4.hour = 13;
    dt4.minute = 15;

    std::cout << "dt1: " << dateTimeToString(dt1) << std::endl;
    std::cout << "dt2: " << dateTimeToString(dt2) << std::endl;
    std::cout << "dt3: " << dateTimeToString(dt3) << std::endl;
    std::cout << "dt4: " << dateTimeToString(dt4) << std::endl;

    std::cout << "\n--- Доступ к полям ---" << std::endl;
    Dish sample = { { "SOUP", 1 }, "Борщ",{ 15, 9, 2025, 8, 0 },{ 120.0, 250.0, 45.50 } };
    std::cout << "Через точку: " << sample.name << ", калорий: " << sample.nutrition.calories << std::endl;

    Dish* ptr = &sample;
    std::cout << "Через указатель: " << ptr->name << ", вес: " << ptr->nutrition.weight << " г" << std::endl;

    std::cout << "\n--- Вложенная структура Dish ---" << std::endl;
    Dish dish1 = {
        { "DISH", 10 },                   // DishId
        "Котлета с пюре",               // name
        { 15, 9, 2025, 11, 30 },          // DateTime
        { 350.5, 300.0, 89.90 }           // Nutrition
    };
    printDish(dish1);

    applyDiscount(dish1, 10.0);
    std::cout << "После скидки 10%: " << nutritionToString(dish1.nutrition) << std::endl;

    std::cout << "\n Массив структур до сортировки" << std::endl;
    const int MAX_DISHES = 10;
    Dish menu[MAX_DISHES];
    int dishCount = 0;

    menu[dishCount++] = { { "SOUP", 2 }, "Щи",{ 15, 9, 2025, 8, 0 },{ 95.0, 250.0, 40.00 } };
    menu[dishCount++] = { { "DISH", 11 }, "Плов",{ 15, 9, 2025, 11, 0 },{ 420.0, 280.0, 95.00 } };
    menu[dishCount++] = { { "SALAD", 5 }, "Салат овощной",{ 15, 9, 2025, 7, 30 },{ 60.0, 150.0, 35.00 } };
    menu[dishCount++] = dish1;

    for (int i = 0; i < dishCount; i++) {
        printDish(menu[i]);
    }

    std::cout << "\n После сортировки по калорийности" << std::endl;
    sortByCalories(menu, dishCount);
    for (int i = 0; i < dishCount; i++) {
        printDish(menu[i]);
    }

    std::cout << "\nСравнение блюд по калорийности" << std::endl;
    if (lessByCalories(menu[0], menu[dishCount - 1])) {
        std::cout << "\"" << menu[0].name << "\" менее калорийно, чем \""
            << menu[dishCount - 1].name << "\"" << std::endl;
    }

    return 0;
}
