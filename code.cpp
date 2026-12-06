#include <iostream>
#include <cmath>
#include <iomanip>
#include <limits>

using namespace std;

// Допоміжна функція для безпечного введення чисел з перевіркою типу та діапазону
template <typename T>
T getValidInput(const string& prompt, T minVal = numeric_limits<T>::lowest(), T maxVal = numeric_limits<T>::max()) {
    T value;
    while (true) {
        cout << prompt;
        if (cin >> value && value >= minVal && value <= maxVal) {
            // Очищаємо буфер від зайвих символів після числа
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return value;
        }
        cout << "Помилка введення! Введіть коректне число";
        if (minVal != numeric_limits<T>::lowest() || maxVal != numeric_limits<T>::max()) {
            cout << " в межах [" << minVal << "; " << maxVal << "]";
        }
        cout << ".\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

// Завдання 1 (Варіант 16): підрахунок точок у заданій області
void task1() {
    cout << "\n--- Завдання 1 (Варіант 16) ---\n";
    double r = getValidInput<double>("Введіть радіус кола r (r > 0): ", 1e-9);
    int n = getValidInput<int>("Введіть кількість точок n (n >= 1): ", 1);

    int count = 0; // Лічильник точок у фігурі

    for (int i = 1; i <= n; i++) {
        cout << "Точка " << i << ":\n";
        double x = getValidInput<double>("  x = ");
        double y = getValidInput<double>("  y = ");

        // Умова 1: точка всередині кола з центром (-r, -r) та радіусом r
        bool inCircle = ((x + r) * (x + r) + (y + r) * (y + r)) <= (r * r);
        
        // Умова 2: ліва нижня частина кола (ліворуч від x = -r та нижче діагоналі y = -x - 2r)
        bool inSector = (x <= -r) && (y <= -x - 2.0 * r);

        if (inCircle && inSector) {
            count++;
        }
    }

    cout << "Кількість точок, що потрапили в область: " << count << "\n";
}

// Завдання 2 (Варіант 21): обчислення виразу та виведення кожного 4-го елемента
void task2() {
    cout << "\n--- Завдання 2 (Варіант 21) ---\n";
    double x = getValidInput<double>("Введіть дійсне число x (x >= 0): ", 0.0);
    int n = getValidInput<int>("Введіть натуральне число n (n >= 1): ", 1);

    double sum = 0.0;
    // Початковий елемент при k = 0: (-1)^0 * x^(0.5) / 1! = sqrt(x)
    double term = sqrt(x); 

    cout << "Кожен 4-й елемент ряду:\n";
    bool hasFourth = false;

    for (int k = 0; k <= n; k++) {
        if (k > 0) {
            // Рекурентний перехід від (k-1)-го до k-го елемента:
            // множимо на (-x) і ділимо на (2k * (2k + 1))
            term = -term * x / ((2.0 * k) * (2.0 * k + 1.0));
        }

        sum += term;

        // Порядковий номер елемента (k + 1) кратний 4 (k = 3, 7, 11...)
        if ((k + 1) % 4 == 0) {
            cout << "  Елемент #" << (k + 1) << " (k = " << k << "): " << term << "\n";
            hasFourth = true;
        }
    }

    if (!hasFourth) {
        cout << "  (Замало елементів для виведення 4-го, потрібно n >= 3)\n";
    }

    // Перевірка коректності піднесення до степеня x (якщо сума < 0, а x дробове)
    if (sum < 0 && floor(x) != x) {
        cout << "Помилка обчислення: основа степеня (сума = " << sum 
             << ") від'ємна при дробовому показнику x.\n";
    } else {
        double result = -0.5 + pow(sum, x);
        cout << fixed << setprecision(6);
        cout << "Значення виразу: " << result << "\n";
        cout.unsetf(ios::fixed);
    }
}

// Завдання 3 (Варіант 28): дослідження ряду на збіжність
void task3() {
    cout << "\n--- Завдання 3 (Варіант 28) ---\n";
    double eps = getValidInput<double>("Введіть точність eps (наприклад, 1e-10): ", 1e-20, 1.0);
    double g = getValidInput<double>("Введіть поріг розбіжності g (наприклад, 1e5): ", 10.0, 1e20);
    int stepM = getValidInput<int>("Введіть крок виведення M (наприклад, 1 або 5): ", 1);

    int n = 1;
    double fact = 1.0;        // Змінна для накопичення n!
    double expVal = exp(3.0); // e^(2*1 + 1) = e^3
    const double e2 = exp(2.0); // Множник e^2 для переходу до наступного члена

    double u = (expVal + n) / sqrt(fact);
    double sum = 0.0;

    cout << fixed << setprecision(15);
    cout << "\nПроцес обчислення суми:\n";

    // Цикл триває, поки |u_n| >= eps (не досягнуто точності) і |u_n| <= g (немає розбіжності)
    while (fabs(u) >= eps && fabs(u) <= g) {
        sum += u;

        if (n % stepM == 0) {
            cout << "n = " << setw(3) << n 
                 << " | u_n = " << setw(20) << u 
                 << " | Наростаюча сума = " << sum << "\n";
        }

        n++;
        fact *= n;          // n! = (n-1)! * n
        expVal *= e2;       // e^(2n+1) = e^(2(n-1)+1) * e^2
        u = (expVal + n) / sqrt(fact);
    }

    cout << "\n--- Підсумок ---\n";
    cout << "Останній обчислений член u_" << n << " = " << u << "\n";
    if (fabs(u) < eps) {
        cout << "Ряд ЗБІЖНИЙ (досягнуто умову |u_n| < eps).\n";
    } else {
        cout << "Ряд РОЗБІЖНИЙ (перевищено поріг |u_n| > g).\n";
    }
    cout << "Фінальна сума ряду: " << sum << "\n";
    cout.unsetf(ios::fixed);
}

int main() {
    // Налаштування кодування для коректного відображення кирилиці (за потреби)
    setlocale(LC_ALL, "");

    int menu;
    do {
        cout << "\n================ МЕНЮ ================\n";
        cout << "1 - Завдання 1 (Варіант 16: Точки в області)\n";
        cout << "2 - Завдання 2 (Варіант 21: Обчислення суми ряду)\n";
        cout << "3 - Завдання 3 (Варіант 28: Дослідження збіжності)\n";
        cout << "-1 - Вихід з програми\n";
        cout << "======================================\n";

        menu = getValidInput<int>("Оберіть пункт меню: ");

        switch (menu) {
            case 1:
                task1();
                break;
            case 2:
                task2();
                break;
            case 3:
                task3();
                break;
            case -1:
                cout << "Завершення роботи програми...\n";
                break;
            default:
                cout << "Невірний номер завдання! Спробуйте ще раз.\n";
        }
    } while (menu != -1);

    return 0;
}