#include <iostream>
#include <cstdlib>
#include <ctime>

// Функция получения последней цифры числа (корректно для отрицательных)
int getLastDigit(int num) {
    int digit = num % 10;
    if (digit < 0) digit = -digit;
    return digit;
}

// Функция слияния для сортировки (слияние двух половин)
void merge(int* arr, int left, int mid, int right, int* temp) {
    int i = left;
    int j = mid + 1;
    int k = left;

    // Слияние по возрастанию последней цифры
    while (i <= mid && j <= right) {
        if (getLastDigit(arr[i]) <= getLastDigit(arr[j])) {
            temp[k++] = arr[i++];
        }
        else {
            temp[k++] = arr[j++];
        }
    }

    // Копируем оставшиеся элементы
    while (i <= mid) {
        temp[k++] = arr[i++];
    }
    while (j <= right) {
        temp[k++] = arr[j++];
    }

    // Переносим обратно в исходный массив
    for (i = left; i <= right; i++) {
        arr[i] = temp[i];
    }
}

// Рекурсивная сортировка слиянием
void mergeSort(int* arr, int left, int right, int* temp) {
    if (left < right) {
        int mid = left + (right - left) / 2;
        mergeSort(arr, left, mid, temp);
        mergeSort(arr, mid + 1, right, temp);
        merge(arr, left, mid, right, temp);
    }
}

int binarySearchLastDigit(int* arr, int size, int targetDigit) {
    int left = 0;
    int right = size - 1;
    int result = -1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        int midDigit = getLastDigit(arr[mid]);

        if (midDigit == targetDigit) {
            result = mid;       // Запоминаем текущий индекс
            right = mid - 1;    // Продолжаем искать слева (для самого левого)
        }
        else if (midDigit < targetDigit) {
            left = mid + 1;
        }
        else {
            right = mid - 1;
        }
    }

    return result;
}

int main() {
    setlocale(LC_ALL, "Russian");
    srand(time(0));

    const int SIZE = 20;
    int arr[SIZE];

    std::cout << "Исходный массив: ";
    for (int i = 0; i < SIZE; i++) {
        arr[i] = rand() % 1001 - 500; // диапазон [-500, 500]
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;

    int* temp = new int[SIZE];
    mergeSort(arr, 0, SIZE - 1, temp);
    delete[] temp;

    std::cout << "Отсортированный массив (по возрастанию последней цифры): ";
    for (int i = 0; i < SIZE; i++) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;


    int testDigits[] = { 0, 1, 2, 5, 9 }; // Примеры цифр для поиска
    for (int d : testDigits) {
        int index = binarySearchLastDigit(arr, SIZE, d);
        std::cout << "Поиск последней цифры " << d << ": ";
        if (index != -1) {
            std::cout << "найден на индексе " << index << " (значение: " << arr[index] << ")" << std::endl;
        }
        else {
            std::cout << "не найден (-1)" << std::endl;
        }
    }

    return 0;
}