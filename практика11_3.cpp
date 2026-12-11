#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <iomanip>

struct Product {
    int id;
    std::string name;
    double price;
    int quantity;
};

// Функция разбора строки CSV
Product parseCSVLine(const std::string& line) {
    Product product;
    std::stringstream ss(line);
    std::string token;

    // Чтение ID
    std::getline(ss, token, ';');
    product.id = std::stoi(token);

    // Чтение названия
    std::getline(ss, product.name, ';');

    // Чтение цены
    std::getline(ss, token, ';');
    product.price = std::stod(token);

    // Чтение количества
    std::getline(ss, token, ';');
    product.quantity = std::stoi(token);

    return product;
}

// Функция записи товара в CSV формате
void writeCSVLine(std::ofstream& file, const Product& product) {
    file << product.id << ";"
        << product.name << ";"
        << std::fixed << std::setprecision(2) << product.price << ";"
        << product.quantity << std::endl;
}

int main() {
    std::cout << "=== РАБОТА С CSV-ФАЙЛАМИ ===" << std::endl;

    // Создание тестового CSV файла
    std::ofstream createFile("products.csv");
    createFile << "ID;Название;Цена;Количество" << std::endl;
    createFile << "1;Молоко;89.50;50" << std::endl;
    createFile << "2;Хлеб;45.00;100" << std::endl;
    createFile << "3;Масло;150.75;30" << std::endl;
    createFile << "4;Сыр;450.00;25" << std::endl;
    createFile << "5;Яйца;120.00;80" << std::endl;
    createFile.close();

    std::cout << "Создан файл products.csv" << std::endl;

    // Чтение CSV файла
    std::ifstream inputFile("products.csv");
    if (!inputFile.is_open()) {
        std::cerr << "Ошибка открытия файла" << std::endl;
        return 1;
    }

    std::vector<Product> products;
    std::string line;

    // Пропуск заголовка
    std::getline(inputFile, line);
    std::cout << "\nЗаголовок: " << line << std::endl;

    // Чтение данных
    while (std::getline(inputFile, line)) {
        if (!line.empty()) {
            products.push_back(parseCSVLine(line));
        }
    }
    inputFile.close();

    // Вывод прочитанных данных
    std::cout << "\n--- Загруженные товары ---" << std::endl;
    std::cout << std::left << std::setw(5) << "ID"
        << std::setw(15) << "Название"
        << std::setw(10) << "Цена"
        << std::setw(10) << "Кол-во"
        << std::setw(12) << "Стоимость" << std::endl;
    std::cout << std::string(52, '-') << std::endl;

    double totalValue = 0;
    for (const auto& p : products) {
        double value = p.price * p.quantity;
        totalValue += value;
        std::cout << std::left << std::setw(5) << p.id
            << std::setw(15) << p.name
            << std::right << std::setw(8) << std::fixed << std::setprecision(2) << p.price
            << std::setw(8) << p.quantity
            << std::setw(12) << value << std::endl;
    }

    std::cout << std::string(52, '-') << std::endl;
    std::cout << "Общая стоимость товаров: " << totalValue << " руб." << std::endl;

    // Добавление нового товара
    std::cout << "\n--- Добавление нового товара ---" << std::endl;
    Product newProduct;
    newProduct.id = products.size() + 1;

    std::cout << "Введите название: ";
    std::cin.ignore();
    std::getline(std::cin, newProduct.name);

    std::cout << "Введите цену: ";
    std::cin >> newProduct.price;

    std::cout << "Введите количество: ";
    std::cin >> newProduct.quantity;

    products.push_back(newProduct);

    // Сохранение обновленных данных
    std::ofstream outputFile("products_updated.csv");
    outputFile << "ID;Название;Цена;Количество" << std::endl;

    for (const auto& p : products) {
        writeCSVLine(outputFile, p);
    }
    outputFile.close();

    std::cout << "\nДанные сохранены в файл products_updated.csv" << std::endl;
    std::cout << "Всего записей: " << products.size() << std::endl;

    return 0;
}