// Лабораторна робота №4, варіант 7 — наслідувана система
// Основа: програма з ЛР3 (FunctionSolver.cpp).
// Усі зміни відносно ЛР3 позначені коментарем  // [НОВЕ]
#include <iostream>
#include <fstream>
#include <sstream>   // [НОВЕ] формування таблиці результатів у рядку
#include <string>    // [НОВЕ] ім'я файлу
#include <cmath>
#include <ctime>     // [НОВЕ] дата і час розрахунку для запису у файл
using namespace std;

// ---------- функції з ЛР3 (без змін) ----------

void checkValidInput(istream& in = cin)
{
    if (in.fail())
        throw "Incorrect input";
    int next = in.peek();
    if (next != EOF && next != '\n' && next != ' ' && next != '\t' && next != '\r')
        throw "Incorrect input";
}

void checkValidParams(int n, double a, double b, double h)
{
    if (n < 3)
        throw "Input correct data: n must be >= 3";
    if (a >= b)
        throw "Input correct data: a must be < b";
    if (h <= 0)
        throw "Input correct data: h must be > 0";
}

double calculate(int n, double x)
{
    double y = 0;
    if (x < 0)
    {
        for (int i = 0; i <= n; i++)
        {
            double p = 1;
            for (int j = 1; j <= n - 1; j++)
                p *= (i - j);
            y += p;
        }
    }
    else
    {
        for (int i = 1; i <= n - 2; i++)
            y += pow(i - x, 2);
    }
    return y;
}

int countSteps(double a, double b, double h)
{
    return (int)floor((b - a) / h + 1e-9);
}

// ---------- нові функції наслідуваної системи ----------

// [НОВЕ] Вхідні дані зібрано в одну структуру
struct Params
{
    int n;
    double a, b, h;
};

// [НОВЕ] Статистика значень y: мінімум, максимум, середнє
struct Stats
{
    double minY, maxY, avgY;
    int count;
};

// [НОВЕ] Введення параметрів з будь-якого потоку: клавіатура (cin) або файл.
// prompts = true — показувати підказки (для клавіатури)
Params readParams(istream& in, bool prompts)
{
    Params p;
    if (prompts) cout << "Input n>=3, n=";
    in >> p.n;   checkValidInput(in);
    if (prompts) cout << "Input a=";
    in >> p.a;   checkValidInput(in);
    if (prompts) cout << "Input b=";
    in >> p.b;   checkValidInput(in);
    if (prompts) cout << "Input step h=";
    in >> p.h;   checkValidInput(in);
    checkValidParams(p.n, p.a, p.b, p.h);
    return p;
}

// [НОВЕ] Читання параметрів з файлу (формат: n a b h через пробіл або з нового рядка)
Params readParamsFromFile(const string& fileName)
{
    ifstream fin(fileName);
    if (!fin.is_open())
        throw "File not found";
    return readParams(fin, false);
}

// [НОВЕ] Обчислення статистики по всіх точках проміжку
Stats calcStats(const Params& p)
{
    Stats s;
    s.count = countSteps(p.a, p.b, p.h) + 1;
    s.minY = s.maxY = calculate(p.n, p.a);
    double sum = 0;
    for (int k = 0; k < s.count; k++)
    {
        double y = calculate(p.n, p.a + k * p.h);
        if (y < s.minY) s.minY = y;
        if (y > s.maxY) s.maxY = y;
        sum += y;
    }
    s.avgY = sum / s.count;
    return s;
}

// [НОВЕ] Таблиця результатів одним рядком — однакова для екрана і для файлу
string buildTable(const Params& p)
{
    ostringstream out;
    int k = countSteps(p.a, p.b, p.h);
    for (int s = 0; s <= k; s++)
    {
        double x = p.a + s * p.h;
        if (fabs(x) < 1e-12) x = 0;
        out << "x= " << x << ";  y= " << calculate(p.n, x) << "\n";
    }
    Stats st = calcStats(p);
    out << "min y= " << st.minY << ";  max y= " << st.maxY
        << ";  average y= " << st.avgY << "  (" << st.count << " points)\n";
    return out.str();
}

// [НОВЕ] Дописування результатів у файл з ім'ям від користувача, з датою і часом
void appendToFile(const string& fileName, const Params& p, const string& table)
{
    ofstream fout(fileName, ios::app);          // ios::app — дописувати в кінець файлу
    if (!fout.is_open())
        throw "Cannot open file for writing";
    time_t now = time(nullptr);
    char stamp[32];
    strftime(stamp, sizeof(stamp), "%Y-%m-%d %H:%M:%S", localtime(&now));
    fout << "=== " << stamp << " ===\n";
    fout << "n= " << p.n << ";  a= " << p.a << ";  b= " << p.b << ";  h= " << p.h << "\n";
    fout << table << "\n";
}

int main()
{
    // [НОВЕ] Меню: розрахунок можна повторювати без перезапуску програми
    while (true)
    {
        cout << "\n1 - input from keyboard\n2 - input from file\n0 - exit\nChoose: ";
        string choice;
        if (!(cin >> choice) || choice == "0")
            break;
        try
        {
            Params p;
            if (choice == "1")
                p = readParams(cin, true);
            else if (choice == "2")
            {
                string inName;
                cout << "Input file name: ";
                cin >> inName;
                p = readParamsFromFile(inName);
                cout << "Read from " << inName << ": n=" << p.n << ", a=" << p.a
                     << ", b=" << p.b << ", h=" << p.h << endl;
            }
            else
            {
                cout << "Unknown menu item" << endl;
                continue;
            }

            string table = buildTable(p);
            cout << table;

            char answer;
            cout << "Write results to file? (y/n): ";
            cin >> answer;
            if (answer == 'y' || answer == 'Y')
            {
                string outName;
                cout << "Output file name: ";          // [НОВЕ] ім'я файлу задає користувач
                cin >> outName;
                appendToFile(outName, p, table);
                cout << "Results appended to " << outName << endl;
            }
        }
        catch (const char* ex)
        {
            cout << ex << endl;
            // [НОВЕ] після помилки програма не завершується, а повертається в меню
            cin.clear();
            cin.ignore(10000, '\n');
        }
    }
    cout << "Goodbye! Thank you for using the program." << endl;
    return 0;
}
