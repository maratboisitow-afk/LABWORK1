#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
#include <limits>
#include <map>

using namespace std;

// Структура записи согласно варианту 37
struct Drink {
    int id;
    string name;
    double volume; // Объем в мл
    double price;  // Цена
    string additives; // Добавки
};

// Имя файла с данными
const string FILENAME = "cafe_menu.csv";

// Функция для разделения строки CSV на поля
vector<string> split(const string& s, char delimiter) {
    vector<string> tokens;
    string token;
    istringstream tokenStream(s);
    while (getline(tokenStream, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// 1. Чтение данных из текстового файла
vector<Drink> loadData() {
    vector<Drink> menu;
    ifstream file(FILENAME);

    // Требование 2: Корректная обработка отсутствия файла
    if (!file.is_open()) {
        cout << "Файл " << FILENAME << " не найден или не может быть открыт. Будет создан новый при записи.\n";
        return menu;
    }

    string line;
    // Пропускаем заголовок (если он есть)
    if (file.good()) {
        getline(file, line);
    }

    while (getline(file, line)) {
        if (line.empty()) continue;
        vector<string> fields = split(line, ';');
        if (fields.size() == 5) {
            try {
                Drink d;
                d.id = stoi(fields[0]);
                d.name = fields[1];
                d.volume = stod(fields[2]);
                d.price = stod(fields[3]);
                d.additives = fields[4];
                menu.push_back(d);
            }
            catch (const exception& e) {
                cout << "Ошибка чтения строки: " << line << endl;
            }
        }
    }

    // Требование 5: Закрыть файл после работы
    file.close();
    return menu;
}

// 2. Запись новых записей в файл (добавление)
void saveData(const vector<Drink>& menu) {
    ofstream file(FILENAME);

    // Требование 1: Проверка успешности открытия
    if (!file.is_open()) {
        cerr << "Ошибка: Не удалось открыть файл для записи!\n";
        return;
    }

    // Заголовок CSV (разделитель - точка с запятой)
    file << "ID;Напиток;Объем;Цена;Добавки\n";

    for (const auto& d : menu) {
        file << d.id << ";"
            << d.name << ";"
            << d.volume << ";"
            << d.price << ";"
            << d.additives << "\n";
    }

    file.close();
    cout << "Данные успешно сохранены в файл " << FILENAME << ".\n";
}

// 3. Поиск записей по критерию (Поиск популярных напитков с добавками)
void searchPopularWithAdditives(const vector<Drink>& menu) {
    cout << "\n--- Поиск популярных напитков с добавками ---\n";

    // "Популярные" обычно означает с добавками и/или определенного объема. 
    // Для простоты будем искать все напитки, у которых есть добавки (не пусто и не "нет")
    bool found = false;
    for (const auto& d : menu) {
        // Проверяем, что поле "Добавки" не пустое и не содержит слово "нет"
        if (!d.additives.empty() && d.additives != "нет" && d.additives != "-") {
            cout << "ID: " << d.id
                << " | Напиток: " << d.name
                << " | Объем: " << d.volume << " мл"
                << " | Цена: " << d.price << " руб."
                << " | Добавки: " << d.additives << "\n";
            found = true;
        }
    }

    if (!found) {
        cout << "Напитки с добавками не найдены.\n";
    }
}

// 4. Вывод статистики по данным
void printStatistics(const vector<Drink>& menu) {
    if (menu.empty()) {
        cout << "Нет данных для статистики.\n";
        return;
    }

    cout << "\n--- Статистика ---\n";

    // 1. Средняя цена
    double totalPrice = 0;
    for (const auto& d : menu) {
        totalPrice += d.price;
    }
    cout << "Средняя цена напитка: " << fixed << setprecision(2) << (totalPrice / menu.size()) << " руб.\n";

    // 2. Самый дорогой напиток
    auto maxPriceIt = max_element(menu.begin(), menu.end(),
        [](const Drink& a, const Drink& b) { return a.price < b.price; });
    cout << "Самый дорогой напиток: " << maxPriceIt->name << " (" << maxPriceIt->price << " руб.)\n";

    // 3. Количество позиций
    cout << "Всего позиций в меню: " << menu.size() << "\n";
}

// Вспомогательная функция для добавления новой записи
void addDrink(vector<Drink>& menu) {
    Drink d;
    cout << "Введите ID: ";
    cin >> d.id;
    cin.ignore(); // Очистка буфера

    cout << "Введите название напитка: ";
    getline(cin, d.name);

    cout << "Введите объем (мл): ";
    cin >> d.volume;

    cout << "Введите цену: ";
    cin >> d.price;
    cin.ignore(); // Очистка буфера

    cout << "Введите добавки (через запятую или 'нет'): ";
    getline(cin, d.additives);

    menu.push_back(d);
    cout << "Запись добавлена в память. Не забудьте сохранить!\n";
}

int main() {
    // Установка кодировки для корректного отображения кириллицы (для Windows)
#ifdef _WIN32
    setlocale(LC_ALL, "Russian");
#endif

    vector<Drink> menu = loadData();
    int choice;

    while (true) {
        cout << "\n=== Меню Кафе (Вариант 37) ===\n";
        cout << "1. Загрузить данные из файла (показать текущие)\n";
        cout << "2. Добавить новую запись\n";
        cout << "3. Сохранить изменения в файл\n";
        cout << "4. Поиск: Популярные напитки с добавками\n";
        cout << "5. Статистика\n";
        cout << "0. Выход\n";
        cout << "Выберите действие: ";
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Ошибка ввода. Введите число.\n";
            continue;
        }

        switch (choice) {
        case 1:
            menu = loadData();
            cout << "Загружено " << menu.size() << " записей.\n";
            for (const auto& d : menu) {
                cout << d.id << " | " << d.name << " | " << d.volume << " | " << d.price << " | " << d.additives << "\n";
            }
            break;
        case 2:
            addDrink(menu);
            break;
        case 3:
            saveData(menu);
            break;
        case 4:
            searchPopularWithAdditives(menu);
            break;
        case 5:
            printStatistics(menu);
            break;
        case 0:
            cout << "Выход из программы.\n";
            return 0;
        default:
            cout << "Неверный пункт меню.\n";
        }
    }

    return 0;
}