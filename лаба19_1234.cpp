#include <iostream>
#include <clocale>
#include <vector>
#include <algorithm>


void customSwap(int& a, int& b) {
    int temp = a;
    a = b;
    b = temp;
}

void printArray(const int arr[], int size) {
    if (size == 0) {
        std::cout << "[пусто]";
        return;
    }
    for (int i = 0; i < size; ++i) {
        std::cout << arr[i] << " ";
    }
    std::cout << std::endl;
}

void copyArray(const int src[], int dst[], int size) {
    for (int i = 0; i < size; ++i) {
        dst[i] = src[i];
    }
}

bool isSorted(const int arr[], int size) {
    for (int i = 0; i < size - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            return false;
        }
    }
    return true;
}


int linearSearch(const int arr[], int size, int target) {
    for (int i = 0; i < size; ++i) {
        if (arr[i] == target) return i;
    }
    return -1;
}

int binarySearch(const int arr[], int size, int target) {
    int left = 0;
    int right = size - 1;

    while (left <= right) {
        int mid = left + (right - left) / 2;
        if (arr[mid] == target) return mid;
        if (arr[mid] < target) left = mid + 1;
        else right = mid - 1;
    }
    return -1;
}

void runPart1() {
    std::cout << "\n=== Часть 1. Алгоритмы поиска ===" << std::endl;
    const int SIZE = 20;
    int arr[SIZE] = { 1, 3, 5, 7, 9, 11, 13, 15, 17, 19, 21, 23, 25, 27, 29, 31, 33, 35, 37, 39 };

    std::cout << "Исходный массив: ";
    printArray(arr, SIZE);

    int existingValue = 15;
    int missingValue = 8;

    std::cout << "\n-- Линейный поиск --" << std::endl;
    std::cout << "Поиск существующего значения (" << existingValue << "): индекс " << linearSearch(arr, SIZE, existingValue) << std::endl;
    std::cout << "Поиск отсутствующего значения (" << missingValue << "): индекс " << linearSearch(arr, SIZE, missingValue) << std::endl;

    std::cout << "\n-- Двоичный поиск --" << std::endl;
    std::cout << "Поиск существующего значения (" << existingValue << "): индекс " << binarySearch(arr, SIZE, existingValue) << std::endl;
    std::cout << "Поиск отсутствующего значения (" << missingValue << "): индекс " << binarySearch(arr, SIZE, missingValue) << std::endl;

    std::cout << "\n-- Двоичный поиск на НЕотсортированном массиве --" << std::endl;
    int unsortedArr[5] = { 9, 2, 7, 1, 5 };
    std::cout << "Неотсортированный массив: ";
    printArray(unsortedArr, 5);
    int target = 7;
    int result = binarySearch(unsortedArr, 5, target);
    std::cout << "Поиск значения " << target << ": индекс " << result << std::endl;
    std::cout << "Объяснение: Двоичный поиск работает только на отсортированных данных." << std::endl;
    std::cout << "На неотсортированном массиве он может вернуть неверный индекс или -1," << std::endl;
    std::cout << "так как алгоритм 'отсекает' половину массива, полагаясь на порядок элементов." << std::endl;
}


void bubbleSort(int arr[], int size) {
    for (int i = 0; i < size - 1; ++i) {
        bool swapped = false;
        for (int j = 0; j < size - i - 1; ++j) {
            if (arr[j] > arr[j + 1]) {
                customSwap(arr[j], arr[j + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void selectionSort(int arr[], int size) {
    for (int i = 0; i < size - 1; ++i) {
        int minIndex = i;
        for (int j = i + 1; j < size; ++j) {
            if (arr[j] < arr[minIndex]) {
                minIndex = j;
            }
        }
        if (minIndex != i) customSwap(arr[i], arr[minIndex]);
    }
}

void insertionSort(int arr[], int size) {
    for (int i = 1; i < size; ++i) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

void runPart2() {
    std::cout << "\n=== Часть 2. Простые сортировки ===" << std::endl;
    const int SIZE = 8;
    int original[] = { 64, 34, 25, 12, 22, 11, 90, 5 };

    int arr1[SIZE], arr2[SIZE], arr3[SIZE];
    copyArray(original, arr1, SIZE);
    copyArray(original, arr2, SIZE);
    copyArray(original, arr3, SIZE);

    std::cout << "Исходный массив:  ";
    printArray(original, SIZE);

    bubbleSort(arr1, SIZE);
    std::cout << "Пузырьковая:      ";
    printArray(arr1, SIZE);

    selectionSort(arr2, SIZE);
    std::cout << "Выбором:          ";
    printArray(arr2, SIZE);

    insertionSort(arr3, SIZE);
    std::cout << "Вставками:        ";
    printArray(arr3, SIZE);
}


int partitionRange(int arr[], int left, int right) {
    int pivot = arr[right];
    int i = left - 1;

    for (int j = left; j < right; ++j) {
        if (arr[j] <= pivot) {
            i++;
            customSwap(arr[i], arr[j]);
        }
    }
    customSwap(arr[i + 1], arr[right]);
    return i + 1;
}

void quickSortRange(int arr[], int left, int right) {
    if (left >= right) return;

    int pivotIndex = partitionRange(arr, left, right);
    quickSortRange(arr, left, pivotIndex - 1);
    quickSortRange(arr, pivotIndex + 1, right);
}

void quickSort(int arr[], int size) {
    if (size <= 1) return;
    quickSortRange(arr, 0, size - 1);
}

void mergeParts(int arr[], int temp[], int left, int mid, int right) {
    int i = left;
    int j = mid + 1;
    int k = left;

    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) temp[k++] = arr[i++];
        else temp[k++] = arr[j++];
    }

    while (i <= mid) temp[k++] = arr[i++];
    while (j <= right) temp[k++] = arr[j++];

    for (i = left; i <= right; ++i) {
        arr[i] = temp[i];
    }
}

void mergeSortRange(int arr[], int temp[], int left, int right) {
    if (left >= right) return;

    int mid = left + (right - left) / 2;
    mergeSortRange(arr, temp, left, mid);
    mergeSortRange(arr, temp, mid + 1, right);
    mergeParts(arr, temp, left, mid, right);
}

void mergeSort(int arr[], int size) {
    if (size <= 1) return;
    int* temp = new int[size]; 
    mergeSortRange(arr, temp, 0, size - 1);
    delete[] temp;             
}

void runPart3() {
    std::cout << "\n=== Часть 3. Быстрая сортировка и сортировка слиянием ===" << std::endl;
    const int SIZE = 8;
    int original[] = { 38, 27, 43, 3, 9, 82, 10, 1 };

    int arr1[SIZE], arr2[SIZE];
    copyArray(original, arr1, SIZE);
    copyArray(original, arr2, SIZE);

    std::cout << "Исходный массив:     ";
    printArray(original, SIZE);

    quickSort(arr1, SIZE);
    std::cout << "Быстрая сортировка:  ";
    printArray(arr1, SIZE);

    mergeSort(arr2, SIZE);
    std::cout << "Сортировка слиянием: ";
    printArray(arr2, SIZE);
}


void testSort(void (*sortFunc)(int[], int), const char* sortName,
    int** testCases, int* sizes, int numCases) {
    std::cout << "\n--- Тестирование: " << sortName << " ---" << std::endl;

    for (int i = 0; i < numCases; ++i) {
        int size = sizes[i];
        int* arrToSort = new int[size > 0 ? size : 1];

        if (size > 0) copyArray(testCases[i], arrToSort, size);

        std::cout << "Набор " << i + 1 << " (размер " << size << ")" << std::endl;
        std::cout << "  До:      ";
        printArray(arrToSort, size);

        sortFunc(arrToSort, size);

        std::cout << "  После:   ";
        printArray(arrToSort, size);
        std::cout << "  isSorted: " << (isSorted(arrToSort, size) ? "true" : "false") << std::endl;
        std::cout << "------------------------" << std::endl;

        delete[] arrToSort;
    }
}

void runPart4() {
    std::cout << "\n=== Часть 4. Проверка корректности ===" << std::endl;

    int case1[1] = {};
    int case2[] = { 42 };
    int case3[] = { 5, 2, 5, 1, 2, 5 };
    int case4[] = { 1, 2, 3, 4, 5, 6 };
    int case5[] = { 9, 7, 5, 3, 1, 0 };

    int* testCases[] = { case1, case2, case3, case4, case5 };
    int sizes[] = { 0, 1, 6, 6, 6 };
    int numCases = 5;

    void (*sortFunctions[])(int[], int) = { bubbleSort, selectionSort, insertionSort, quickSort, mergeSort };
    const char* sortNames[] = { "Пузырьковая", "Выбором", "Вставками", "Быстрая", "Слиянием" };

    for (int i = 0; i < 5; ++i) {
        testSort(sortFunctions[i], sortNames[i], testCases, sizes, numCases);
    }
}


void runPart5() {
    std::cout << "\n=== Часть 5. Стандартные средства ===" << std::endl;

    // 1. Замена массива на std::vector
    std::vector<int> vec = { 38, 27, 43, 3, 9, 82, 10, 1 };

    std::cout << "Исходный вектор: ";
    for (int val : vec) std::cout << val << " ";
    std::cout << std::endl;

    // 2. Сортировка через std::sort
    std::sort(vec.begin(), vec.end());

    std::cout << "После std::sort: ";
    for (int val : vec) std::cout << val << " ";
    std::cout << std::endl;

    // 3. Поиск через std::binary_search
    int target = 27;
    bool found = std::binary_search(vec.begin(), vec.end(), target);
    std::cout << "Поиск значения " << target << " через std::binary_search: ";
    if (found) std::cout << "Найдено (true)" << std::endl;
    else std::cout << "Не найдено (false)" << std::endl;

    int missingTarget = 100;
    bool foundMissing = std::binary_search(vec.begin(), vec.end(), missingTarget);
    std::cout << "Поиск значения " << missingTarget << ": " << (foundMissing ? "Найдено" : "Не найдено") << std::endl;

    // 4. Сравнение результата std::sort с собственной сортировкой слиянием
    std::vector<int> vecForMerge = { 38, 27, 43, 3, 9, 82, 10, 1 };
    if (!vecForMerge.empty()) {
        mergeSort(vecForMerge.data(), vecForMerge.size());
    }

    bool isEqual = true;
    if (vec.size() != vecForMerge.size()) isEqual = false;
    else {
        for (size_t i = 0; i < vec.size(); ++i) {
            if (vec[i] != vecForMerge[i]) {
                isEqual = false;
                break;
            }
        }
    }

    std::cout << "\nСравнение результатов сортировок:" << std::endl;
    std::cout << "std::sort:         ";
    for (int val : vec) std::cout << val << " ";
    std::cout << std::endl;

    std::cout << "custom mergeSort:  ";
    for (int val : vecForMerge) std::cout << val << " ";
    std::cout << std::endl;

    if (isEqual) {
        std::cout << "РЕЗУЛЬТАТ СОВПАДАЕТ: сортировка слиянием и std::sort дали одинаковый результат." << std::endl;
    }
    else {
        std::cout << "ВНИМАНИЕ: результаты сортировок НЕ СОВПАДАЮТ!" << std::endl;
    }
}


int main() {
    setlocale(LC_ALL, "Russian");

    runPart1();
    runPart2();
    runPart3();
    runPart4();
    runPart5();

    std::cout << "\nВсе задания выполнены." << std::endl;
    return 0;
}