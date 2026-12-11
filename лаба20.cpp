#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <algorithm>
#include <numeric>
#include <ctime>

using namespace std;

// === КОНСТАНТЫ ===
// Имена файлов
const string FILE_NUMS = "numbers.txt";
const string FILE_NUMS_RES = "numbers_result.txt";
const string FILE_TEXT = "text.txt";
const string FILE_TEXT_RES = "text_result.txt";
const string FILE_STRUCT = "books.txt";
const string FILE_STRUCT_SORTED = "books_sorted.txt";
const string FILE_STRUCT_FILTERED = "books_filtered.txt";
const string FILE_JOURNAL = "journal.txt";

// Буферы
const int BUF_SIZE = 256;

// Вариант 2: Книга
struct Book {
    string title;
    int year;
    int pages;
};

// === ВСПОМОГАТЕЛЬНЫЕ ФУНКЦИИ ===
void printSeparator() {
    cout << "--------------------------------------------------" << endl;
}

// === ЧАСТЬ 1: Чтение чисел ===
void part1_Numbers() {
    printSeparator();
    cout << "ЧАСТЬ 1: Чтение чисел" << endl;

    // 1. Подготовка файла (создаем, если нет)
    {
        ofstream out(FILE_NUMS);
        if (out.is_open()) {
            for (int i = 0; i < 30; ++i) out << (i * 3 + 5) << " "; // Генерация 30 чисел
            out.close();
        }
    }

    // 2. Чтение с обработкой ошибок
    ifstream in(FILE_NUMS);
    if (!in.is_open()) {
        cerr << "Ошибка: Файл " << FILE_NUMS << " отсутствует или недоступен." << endl;
        return;
    }

    vector<int> numbers;
    string token;
    // Используем явный буфер для чтения
    char buffer[BUF_SIZE];
    while (in >> buffer) {
        try {
            numbers.push_back(stoi(buffer));
        }
        catch (...) {
            cerr << "Предупреждение: Пропущено нечисловое значение: " << buffer << endl;
        }
    }
    in.close();

    if (numbers.empty()) {
        cout << "Сообщение: Данные отсутствуют (файл пуст или содержит только ошибки)." << endl;
        return;
    }

    // 3. Вычисления
    long long sum = accumulate(numbers.begin(), numbers.end(), 0LL);
    double avg = static_cast<double>(sum) / numbers.size();
    int minVal = *min_element(numbers.begin(), numbers.end());
    int maxVal = *max_element(numbers.begin(), numbers.end());

    // 4. Запись результатов
    ofstream out(FILE_NUMS_RES);
    if (out.is_open()) {
        out << "Сумма: " << sum << "\n";
        out << "Среднее: " << fixed << setprecision(2) << avg << "\n";
        out << "Минимум: " << minVal << "\n";
        out << "Максимум: " << maxVal << "\n";
        out.close();
        cout << "Результаты записаны в " << FILE_NUMS_RES << endl;
    }
}

// === ЧАСТЬ 2: Обработка текста ===
void part2_Text() {
    printSeparator();
    cout << "ЧАСТЬ 2: Обработка текста" << endl;

    // Создаем тестовый файл
    {
        ofstream out(FILE_TEXT);
        if (out.is_open()) {
            out << "Это первая строка.\n";
            out << "Вторая строка содержит слово C++.\n";
            out << "Третья строка самая длинная, потому что в ней много слов и она демонстрирует работу программы.\n";
            out << "Еще одна строка.\n";
            out.close();
        }
    }

    ifstream in(FILE_TEXT);
    if (!in.is_open()) {
        cerr << "Ошибка открытия " << FILE_TEXT << endl;
        return;
    }

    string line;
    int lineCount = 0, wordCount = 0, charCount = 0;
    string longestLine = "";
    string targetWord = "C++"; // Заданное слово
    vector<string> filteredLines;

    // Явный буфер для построчного чтения
    char buffer[BUF_SIZE];
    while (in.getline(buffer, BUF_SIZE)) {
        line = string(buffer);
        lineCount++;
        charCount += line.length();

        // Подсчет слов
        stringstream ss(line);
        string word;
        while (ss >> word) {
            wordCount++;
        }

        // Поиск самой длинной строки
        if (line.length() > longestLine.length()) {
            longestLine = line;
        }

        // Фильтрация по слову
        if (line.find(targetWord) != string::npos) {
            filteredLines.push_back(line);
        }
    }
    in.close();

    // Вывод статистики
    cout << "Строк: " << lineCount << ", Слов: " << wordCount << ", Символов: " << charCount << endl;
    cout << "Самая длинная строка: " << longestLine << endl;

    // Запись в новый файл
    ofstream out(FILE_TEXT_RES);
    if (out.is_open()) {
        for (const auto& l : filteredLines) {
            out << l << "\n";
        }
        out.close();
        cout << "Строки со словом '" << targetWord << "' записаны в " << FILE_TEXT_RES << endl;
    }
}

// === ЧАСТЬ 3: Структурированные данные (Вариант 2) ===
void part3_Struct() {
    printSeparator();
    cout << "ЧАСТЬ 3: Структурированные данные (Книги)" << endl;

    // 1. Создание файла (не менее 10 записей)
    {
        ofstream out(FILE_STRUCT);
        if (out.is_open()) {
            // Формат: Название;Год;Страницы
            out << "Книга А;1995;300\n";
            out << "Книга Б;2005;150\n";
            out << "Книга В;1980;400\n";
            out << "Книга Г;2010;250\n";
            out << "Книга Д;1999;100\n";
            out << "Книга Е;2020;500\n";
            out << "Книга Ж;1970;200\n";
            out << "Книга З;2001;350\n";
            out << "Книга И;2015;120\n";
            out << "Книга К;1990;280\n";
            out.close();
        }
    }

    ifstream in(FILE_STRUCT);
    if (!in.is_open()) {
        cerr << "Ошибка открытия файла записей." << endl;
        return;
    }

    vector<Book> books;
    string line;
    char buffer[BUF_SIZE];

    // 2. Чтение и парсинг
    while (in.getline(buffer, BUF_SIZE)) {
        line = string(buffer);
        stringstream ss(line);
        string title, yearStr, pagesStr;

        getline(ss, title, ';');
        getline(ss, yearStr, ';');
        getline(ss, pagesStr, ';');

        try {
            if (title.empty() || yearStr.empty() || pagesStr.empty()) throw runtime_error("Empty field");
            Book b;
            b.title = title;
            b.year = stoi(yearStr);
            b.pages = stoi(pagesStr);
            books.push_back(b);
        }
        catch (...) {
            cerr << "Предупреждение: Пропущена некорректная строка: " << line << endl;
        }
    }
    in.close();

    // 3. Сортировка (по году, по возрастанию)
    sort(books.begin(), books.end(), [](const Book& a, const Book& b) {
        return a.year < b.year;
        });

    // Вычисление (Среднее число страниц)
    double sumPages = 0;
    for (const auto& b : books) sumPages += b.pages;
    double avgPages = books.empty() ? 0 : sumPages / books.size();
    cout << "Среднее число страниц: " << avgPages << endl;

    // Запись отсортированных
    ofstream outSorted(FILE_STRUCT_SORTED);
    if (outSorted.is_open()) {
        for (const auto& b : books) {
            outSorted << b.title << ";" << b.year << ";" << b.pages << "\n";
        }
        outSorted.close();
    }

    // Запись отфильтрованных (Изданные до 2000 года)
    ofstream outFiltered(FILE_STRUCT_FILTERED);
    if (outFiltered.is_open()) {
        for (const auto& b : books) {
            if (b.year < 2000) {
                outFiltered << b.title << ";" << b.year << ";" << b.pages << "\n";
            }
        }
        outFiltered.close();
    }
    cout << "Данные обработаны и записаны в файлы." << endl;
}

// === ЧАСТЬ 4: Дописывание и журнал ===
void part4_Journal() {
    printSeparator();
    cout << "ЧАСТЬ 4: Журнал" << endl;

    // 1. Добавление записи в конец файла
    // Используем файл структуры как пример
    ofstream outAppend(FILE_STRUCT, ios::app);
    if (outAppend.is_open()) {
        outAppend << "Книга Новая;2024;600\n";
        outAppend.close();
        cout << "Запись добавлена в " << FILE_STRUCT << endl;
    }
    else {
        cerr << "Не удалось открыть файл для дописывания." << endl;
    }

    // 2. Журнал работы
    ofstream log(FILE_JOURNAL, ios::app);
    if (log.is_open()) {
        time_t now = time(0);
        char* dt = ctime(&now);
        string timeStr(dt);
        if (!timeStr.empty() && timeStr.back() == '\n') timeStr.pop_back();

        log << "[" << timeStr << "] Выполнено добавление записи в " << FILE_STRUCT << endl;
        log.close();
    }
}

// === ЧАСТЬ 5: Обработка ошибок (Проверка) ===
void part5_ErrorCheck() {
    printSeparator();
    cout << "ЧАСТЬ 5: Проверка обработки ошибок" << endl;

    // Тест 1: Файл отсутствует
    cout << "Тест: Отсутствующий файл" << endl;
    ifstream f1("non_existent.txt");
    if (!f1) cout << "  -> Корректно: Программа не упала, выдала сообщение." << endl;

    // Тест 2: Файл пуст
    cout << "Тест: Пустой файл" << endl;
    {
        ofstream tmp("empty.txt"); tmp.close();
    }
    ifstream f2("empty.txt");
    if (f2.peek() == EOF) cout << "  -> Корректно: Обнаружен пустой файл." << endl;

    // Тест 3: Нечисловые данные в числовом поле
    cout << "Тест: Нечисловые данные" << endl;
    {
        ofstream tmp("bad_data.txt");
        tmp << "100\nabc\n200"; // abc вызовет ошибку
        tmp.close();
    }
    ifstream f3("bad_data.txt");
    int val;
    char buf[BUF_SIZE];
    while (f3 >> buf) {
        try {
            stoi(buf);
        }
        catch (...) {
            cout << "  -> Корректно: Обработано исключение для " << buf << endl;
        }
    }

    // Тест 4: Превышение размера массива/буфера
    cout << "Тест: Превышение буфера" << endl;
    {
        ofstream tmp("long_line.txt");
        for (int i = 0; i < 300; i++) tmp << "A"; // Строка длиннее BUF_SIZE
        tmp.close();
    }
    ifstream f4("long_line.txt");
    char bigBuf[BUF_SIZE]; // Например, 256
    f4.getline(bigBuf, BUF_SIZE);
    if (f4.fail()) {
        cout << "  -> Корректно: Поток остановился на пределе буфера (предупреждение)." << endl;
    }
    f4.close();

    // Очистка тестовых файлов
    remove("empty.txt");
    remove("bad_data.txt");
    remove("long_line.txt");
}

int main() {
    setlocale(LC_ALL, "Russian");

    part1_Numbers();
    part2_Text();
    part3_Struct();
    part4_Journal();
    part5_ErrorCheck();

    cout << "\nРабота программы завершена." << endl;
    return 0;
}