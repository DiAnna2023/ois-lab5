// Лабораторна робота №5, варіант 16 — програма табулювання функції
// (версія з ЛР №4: функції, обробка винятків, пакетний режим, CSV)
// Основа: програма з ЛР №3. Обчислювальне ядро (parseNumber, parseN,
// countPoints, checkValidParams, calcY, tabulate, printTable) не змінено.
// Усі зміни позначено коментарем [ЛР4].
//      | prod_{i=0}^{n-1} (i + i),                       x <= 0
//  y = |
//      | sum_{i=0}^{n-1} sum_{j=0}^{n-1} (x+j)/(i+j+1),  x > 0
#include <iostream>
#include <iomanip>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <cmath>
#include <stdexcept>
#include <algorithm>              // [ЛР4] min_element / max_element
#ifdef _WIN32
#include <windows.h>
#endif
using namespace std;

const long long MAX_POINTS = 1000;   // найбільша кількість точок
const int MAX_N = 100000;            // найбільше n
const double MAX_OPS = 1e8;          // найбільша кількість операцій n² · K
const double EPS = 1e-9;             // допуск для порівняння дійсних чисел

struct Point {
    double x;
    double y;
};

// Перетворює рядок на число. Виняток, якщо рядок не є числом повністю.
double parseNumber(const string& s) {
    istringstream in(s);
    double v;
    char extra;
    if (!(in >> v) || (in >> extra) || !isfinite(v))
        throw invalid_argument("потрібно ввести число");
    return v;
}

// Перетворює рядок на n. Виняток, якщо n не ціле або поза межами.
int parseN(const string& s) {
    double v = parseNumber(s);
    if (v != floor(v) || v < 1 || v > MAX_N)
        throw invalid_argument("n має бути цілим числом від 1 до 100000");
    return (int)v;
}

// Кількість точок x_k = a + (k - 1) · h на проміжку [a; b]
long long countPoints(double a, double b, double h) {
    return (long long)floor((b - a) / h + EPS) + 1;
}

// Перевіряє, чи можна виконати розрахунок з такими параметрами
void checkValidParams(int n, double a, double b, double h) {
    if (n < 1 || n > MAX_N)
        throw invalid_argument("n має бути цілим числом від 1 до 100000");
    if (a >= b)
        throw invalid_argument("має виконуватися умова a < b");
    if (h <= 0)
        throw invalid_argument("крок має бути додатним");
    if ((b - a) / h + 1 > MAX_POINTS)
        throw invalid_argument("забагато точок (більше 1000)");
    if ((double)n * n * countPoints(a, b, h) > MAX_OPS)
        throw invalid_argument("забагато обчислень (n² · K > 10^8)");
}

double calcY(double x, int n) {
    double y;
    if (x <= 0) {
        y = 1;                         // нейтральний елемент добутку
        for (int i = 0; i <= n - 1; i++)
            y *= (i + i);
    } else {
        y = 0;                         // нейтральний елемент суми
        for (int i = 0; i <= n - 1; i++) {
            double s = 0;
            for (int j = 0; j <= n - 1; j++)
                s += (x + j) / (i + j + 1);  // знаменник >= 1
            y += s;
        }
    }
    return y;
}

// Обчислює всі точки проміжку; спочатку перевіряє параметри
vector<Point> tabulate(int n, double a, double b, double h) {
    checkValidParams(n, a, b, h);
    vector<Point> res;
    long long count = countPoints(a, b, h);
    for (long long k = 0; k < count; k++) {
        double x = a + k * h;          // без накопичення похибки
        if (fabs(x) < EPS) x = 0;      // 0.1·3 − 0.3 ≠ 0 через похибку
        res.push_back({ x, calcY(x, n) });
    }
    return res;
}

void printTable(ostream& out, int n, double a, double b, double h,
                const vector<Point>& pts) {
    out << "Варіант 16, n = " << n << ", [a; b] = [" << a << "; " << b
        << "], h = " << h << "\n";
    out << string(46, '-') << "\n";
    // setw рахує байти, а не літери, тому слово «гілка» вирівняно вручну
    out << setw(5) << "k" << setw(12) << "x" << "     гілка"
        << setw(19) << "y" << "\n";
    out << string(46, '-') << "\n";
    for (size_t k = 0; k < pts.size(); k++)
        out << setw(5) << k + 1 << setw(12) << pts[k].x
            << setw(10) << (pts[k].x <= 0 ? "x<=0" : "x>0")
            << setw(19) << pts[k].y << "\n";
    out << string(46, '-') << "\n";
    out << "Обчислено точок: " << pts.size() << "\n";
}


// ================= [ЛР4] нова функціональність =================

// [ЛР4] Параметри одного розрахунку та його результат
struct Params {
    int n;
    double a, b, h;
};

struct Run {
    Params p;
    vector<Point> pts;
};

// [ЛР4] F9: підсумки по таблиці
struct Summary {
    double minY, maxY;
    int first;                         // точок у гілці x <= 0
    int second;                        // точок у гілці x > 0
};

Summary summarize(const vector<Point>& pts) {
    if (pts.empty()) throw invalid_argument("порожня таблиця");
    auto cmp = [](const Point& l, const Point& r) { return l.y < r.y; };
    Summary s;
    s.minY = min_element(pts.begin(), pts.end(), cmp)->y;
    s.maxY = max_element(pts.begin(), pts.end(), cmp)->y;
    s.first = (int)count_if(pts.begin(), pts.end(),
                            [](const Point& p) { return p.x <= 0; });
    s.second = (int)pts.size() - s.first;
    return s;
}

void printSummary(ostream& out, const Summary& s) {
    out << "Мінімум y = " << s.minY << ", максимум y = " << s.maxY << "\n";
    out << "Точок у гілці x<=0: " << s.first
        << ", у гілці x>0: " << s.second << "\n";
}

// [ЛР4] F7: розбір рядка "n a b h" з вхідного файлу (повторно
// використовує перевірки parseN, parseNumber, checkValidParams з ЛР №3)
Params parseParamsLine(const string& line) {
    istringstream in(line);
    string sn, sa, sb, sh, extra;
    if (!(in >> sn >> sa >> sb >> sh))
        throw invalid_argument("потрібно 4 значення: n a b h");
    if (in >> extra)
        throw invalid_argument("зайві значення в рядку");
    Params p{ parseN(sn), parseNumber(sa),
              parseNumber(sb), parseNumber(sh) };
    checkValidParams(p.n, p.a, p.b, p.h);
    return p;
}

// [ЛР4] F7, N8: зчитує всі набори з файлу. Рядки, що починаються з '#',
// і порожні рядки пропускаються. Помилковий рядок не зупиняє обробку:
// його номер і причина додаються до errors.
vector<Params> readParamsFile(istream& in, vector<string>& errors) {
    vector<Params> res;
    string line;
    int num = 0;
    while (getline(in, line)) {
        num++;
        size_t pos = line.find_first_not_of(" \t\r");
        if (pos == string::npos || line[pos] == '#') continue;
        try {
            res.push_back(parseParamsLine(line));
        } catch (const invalid_argument& e) {
            errors.push_back("рядок " + to_string(num) + ": " + e.what());
        }
    }
    return res;
}

// [ЛР4] Збереження у TXT — формат ЛР №3 без змін (вимога N7)
void saveTxt(const string& name, const vector<Run>& runs) {
    ofstream fout(name, ios::app);
    if (!fout) throw runtime_error("не вдалося відкрити файл " + name);
    fout << fixed << setprecision(4);
    for (const Run& r : runs) {
        printTable(fout, r.p.n, r.p.a, r.p.b, r.p.h, r.pts);
        fout << "\n";
    }
}

// [ЛР4] F8: збереження у CSV для Excel. Роздільник ';' і десяткова
// кома — як в українських регіональних налаштуваннях; мітка BOM потрібна,
// щоб Excel правильно показав кирилицю в UTF-8.
string csvNumber(double v) {
    ostringstream s;
    s << fixed << setprecision(6) << v;
    string r = s.str();
    replace(r.begin(), r.end(), '.', ',');
    return r;
}

void saveCsv(const string& name, const vector<Run>& runs) {
    ofstream fout(name, ios::binary);  // CSV перезаписується повністю
    if (!fout) throw runtime_error("не вдалося відкрити файл " + name);
    fout << "\xEF\xBB\xBF";            // BOM UTF-8
    fout << "набір;n;a;b;h;k;x;гілка;y\r\n";
    for (size_t r = 0; r < runs.size(); r++) {
        const Params& p = runs[r].p;
        for (size_t k = 0; k < runs[r].pts.size(); k++) {
            const Point& pt = runs[r].pts[k];
            fout << r + 1 << ';' << p.n << ';' << csvNumber(p.a) << ';'
                 << csvNumber(p.b) << ';' << csvNumber(p.h) << ';' << k + 1
                 << ';' << csvNumber(pt.x) << ';'
                 << (pt.x <= 0 ? "x<=0" : "x>0") << ';'
                 << csvNumber(pt.y) << "\r\n";
        }
    }
}

// ---------------- діалог з користувачем ----------------
struct EndOfInput {};                  // [ЛР4] кінець вводу (Ctrl+Z)

string readLine(const string& prompt) {
    string line;
    cout << prompt;
    if (!getline(cin, line)) throw EndOfInput{};
    return line;
}

// [ЛР4] F10: вибір пункту меню з дозволених варіантів
int askChoice(const string& prompt, int maxChoice) {
    while (true) {
        string s = readLine(prompt);
        if (s.size() == 1 && s[0] >= '0' && s[0] <= '0' + maxChoice)
            return s[0] - '0';
        cout << "  Введіть число від 0 до " << maxChoice << ".\n";
    }
}

// Ручне введення — діалог з ЛР №3; [ЛР4] тепер повертає Run
Run inputManually() {
    while (true) {
        try {
            Params p;
            p.n = parseN(readLine("Введіть n (ціле, n >= 1): "));
            p.a = parseNumber(readLine("Введіть початок проміжку a: "));
            p.b = parseNumber(readLine("Введіть кінець проміжку b: "));
            p.h = parseNumber(readLine("Введіть крок h (h > 0): "));
            return { p, tabulate(p.n, p.a, p.b, p.h) };
        } catch (const invalid_argument& e) {
            cout << "  Помилка: " << e.what() << ". Повторіть введення.\n";
        }
    }
}

// [ЛР4] F7: пакетний режим — параметри з файлу
vector<Run> inputFromFile() {
    string name = readLine("Ім'я файлу з параметрами: ");
    ifstream fin(name);
    if (!fin) throw runtime_error("не вдалося відкрити файл " + name);
    vector<string> errors;
    vector<Params> list = readParamsFile(fin, errors);
    for (const string& e : errors)
        cout << "  Пропущено " << e << "\n";
    vector<Run> runs;
    for (const Params& p : list)
        runs.push_back({ p, tabulate(p.n, p.a, p.b, p.h) });
    cout << "Зчитано наборів: " << runs.size()
         << ", пропущено з помилками: " << errors.size() << "\n";
    return runs;
}

// [ЛР4] Виведення таблиць з підсумками та вибір формату збереження
void showAndSave(const vector<Run>& runs) {
    for (const Run& r : runs) {
        cout << "\n";
        printTable(cout, r.p.n, r.p.a, r.p.b, r.p.h, r.pts);
        printSummary(cout, summarize(r.pts));
    }
    if (runs.empty()) return;
    int c = askChoice(
        "\nЗберегти результати? 0 — ні, 1 — TXT, 2 — CSV: ", 2);
    if (c == 0) return;
    string def = (c == 1) ? "results.txt" : "results.csv";
    string name = readLine("Ім'я файлу (Enter — " + def + "): ");
    if (name.empty()) name = def;
    if (c == 1) saveTxt(name, runs);
    else saveCsv(name, runs);
    cout << "Результати збережено у файл " << name << "\n";
}

#ifndef UNIT_TEST
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);       // українські літери у консолі
    SetConsoleCP(CP_UTF8);
#endif
    cout << fixed << setprecision(4);
    cout << "Табулювання функції y(x), варіант 16 (версія 2.0)\n";
    try {
        while (true) {
            // [ЛР4] F10: меню замість запитання «Новий розрахунок? (y/n)»
            cout << "\n1 — ввести параметри вручну\n"
                    "2 — зчитати параметри з файлу\n"
                    "0 — вихід\n";
            int c = askChoice("Ваш вибір: ", 2);
            if (c == 0) break;
            try {
                if (c == 1) showAndSave({ inputManually() });
                else showAndSave(inputFromFile());
            } catch (const runtime_error& e) {
                // помилка роботи з файлом не завершує програму
                cout << "  Помилка: " << e.what() << "\n";
            }
        }
    } catch (const EndOfInput&) {
        cout << "\n";
    } catch (const exception& e) {
        cout << "Помилка: " << e.what() << "\n";
        return 1;
    }
    cout << "Роботу завершено.\n";
    return 0;
}
#endif
