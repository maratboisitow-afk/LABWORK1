#include <iostream>
#include <vector>
#include <iomanip>

using namespace std;

long long calls_naive = 0;
long long calls_memo = 0;

long long fib_naive(int n) {
    calls_naive++;
    if (n <= 1) return n;
    return fib_naive(n - 1) + fib_naive(n - 2);
}

long long fib_memo(int n, vector<long long>& memo) {
    calls_memo++;
    if (n <= 1) return n;
    if (memo[n] != -1) {
        return memo[n];
    }
    memo[n] = fib_memo(n - 1, memo) + fib_memo(n - 2, memo);
    return memo[n];
}

long long fib_memoization_wrapper(int n) {
    calls_memo = 0;
    vector<long long> memo(n + 1, -1);
    return fib_memo(n, memo);
}

long long fib_iterative(int n) {
    if (n <= 1) return n;
    long long a = 0, b = 1, c;
    for (int i = 2; i <= n; i++) {
        c = a + b;
        a = b;
        b = c;
    }
    return b;
}

int main() {
    setlocale(LC_ALL, "Russian");

    cout << "Таблица результатов (Шаг n = 5)" << endl;
    cout << "-------------------------------------------------------------" << endl;
    cout << setw(5) << "n"
        << setw(15) << "fib(n)"
        << setw(20) << "Вызовы (Naive)"
        << setw(20) << "Вызовы (Memo)"
        << setw(15) << "Отношение" << endl;
    cout << "-------------------------------------------------------------" << endl;

    vector<int> test_values = { 10, 15, 20, 25, 30 };

    for (int n : test_values) {
        calls_naive = 0;
        long long res_naive = fib_naive(n);

        long long res_memo = fib_memoization_wrapper(n);

        long long res_iter = fib_iterative(n);

        if (res_naive != res_memo || res_naive != res_iter) {
            cerr << "Ошибка: результаты не совпадают для n=" << n << endl;
        }

        double ratio = (double)calls_naive / calls_memo;

        cout << setw(5) << n
            << setw(15) << res_naive
            << setw(20) << calls_naive
            << setw(20) << calls_memo
            << setw(15) << fixed << setprecision(2) << ratio << endl;
    }

    return 0;
}