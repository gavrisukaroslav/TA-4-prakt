// Практична робота №4. Комбінаторні та рекурсивні алгоритми
// Варіант 3. n = 4, множина {X, Y, Z}.

#include <iostream>
#include <vector>
#include <string>
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

long long callsFib = 0;                 // лічильник викликів наївного fib

// ---------- Факторіал (рекурсивно) ----------
// Базовий випадок: 0! = 1. Без нього рекурсія ніколи б не зупинилась.
long long factorial(int n, int depth = 0) {
    cout << string(depth * 2, ' ') << "factorial(" << n << ")\n";
    if (n == 0) return 1;               // базовий випадок
    return n * factorial(n - 1, depth + 1);
}

// ---------- Фібоначчі (рекурсивно) ----------
// fib(1) = fib(2) = 1
long long fib(int n) {
    callsFib++;
    if (n <= 2) return 1;               // базовий випадок
    return fib(n - 1) + fib(n - 2);
}

// ---------- Фібоначчі (ітеративно) ----------
long long fib_iter(int n) {
    if (n <= 2) return 1;
    long long a = 1, b = 1;
    for (int i = 3; i <= n; i++) {
        long long c = a + b;
        a = b;
        b = c;
    }
    return b;
}

// ---------- Перестановки (рекурсивно) ----------
// cur - частково побудована перестановка, used - які елементи вже взяті
int permCount = 0;
void permute(const vector<char>& s, vector<char>& cur, vector<bool>& used) {
    if (cur.size() == s.size()) {       // базовий випадок: усі позиції заповнено
        permCount++;
        cout << "  " << permCount << ") ";
        for (char c : cur) cout << c << " ";
        cout << "\n";
        return;
    }
    for (size_t i = 0; i < s.size(); i++) {
        if (used[i]) continue;
        used[i] = true;
        cur.push_back(s[i]);
        permute(s, cur, used);          // рекурсія для меншої задачі
        cur.pop_back();                 // відкат (backtracking)
        used[i] = false;
    }
}

// ---------- Комбінації ----------
// Кількість: C(n, k) = n! / (k! * (n - k)!)
long long factIter(int n) {
    long long r = 1;
    for (int i = 2; i <= n; i++) r *= i;
    return r;
}
long long C(int n, int k) {
    return factIter(n) / (factIter(k) * factIter(n - k));
}

// Рекурсивна генерація всіх комбінацій по k елементів
void combos(const vector<char>& s, int k, size_t start, vector<char>& cur) {
    if ((int)cur.size() == k) {
        cout << "  { ";
        for (char c : cur) cout << c << " ";
        cout << "}\n";
        return;
    }
    for (size_t i = start; i < s.size(); i++) {
        cur.push_back(s[i]);
        combos(s, k, i + 1, cur);
        cur.pop_back();
    }
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(65001);          // кирилиця в консолі Windows
#endif
    const int n = 4;
    vector<char> s = {'X', 'Y', 'Z'};

    cout << "=== Варіант 3: n = 4, множина {X, Y, Z} ===\n\n";

    cout << "1. Факторіал (дерево викликів factorial(4)):\n";
    long long f = factorial(n);
    cout << "   " << n << "! = " << f << "\n\n";

    cout << "2. Фібоначчі:\n";
    callsFib = 0;
    long long fr = fib(n);
    long long calls4 = callsFib;
    long long fi = fib_iter(n);
    cout << "   fib(" << n << ") рекурсивно  = " << fr << "  (викликів: " << calls4 << ")\n";
    cout << "   fib(" << n << ") ітеративно  = " << fi << "\n";
    cout << "   Результати " << (fr == fi ? "збігаються" : "НЕ збігаються") << "\n\n";

    cout << "3. Порівняння кількості викликів наївного fib:\n";
    int tests[] = {4, 10, 20, 30};
    for (int t : tests) {
        callsFib = 0;
        long long v = fib(t);
        cout << "   n = " << t << ": fib = " << v << ", викликів = " << callsFib
             << ", ітеративно = " << fib_iter(t) << " (" << t - 2 << " додавань)\n";
    }
    cout << "\n";

    cout << "4. Усі перестановки {X, Y, Z}:\n";
    vector<char> cur;
    vector<bool> used(s.size(), false);
    permute(s, cur, used);
    cout << "   Усього: " << permCount << " (3! = " << factIter(3) << ")\n\n";

    cout << "5. Комбінації:\n";
    cout << "   C(3, 2) = " << C(3, 2) << ". Усі комбінації по 2:\n";
    cur.clear();
    combos(s, 2, 0, cur);
    cout << "   Для порівняння: C(3,0)=" << C(3, 0) << ", C(3,1)=" << C(3, 1)
         << ", C(3,2)=" << C(3, 2) << ", C(3,3)=" << C(3, 3) << "\n";
    return 0;
}
