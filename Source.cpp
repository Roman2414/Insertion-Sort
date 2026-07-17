#include <iostream>
#include <cmath>
#include <string>
#include <cassert>
#include <windows.h>
using namespace std;
#pragma pack(1)
const int maxSize = 2000;
class Insertion {
private:
    int N = 1;
    int M = 1;
    int PUNKT = 1;
public:
    // Методы инициализации
     //инициализирует объект прямой, коэффициенты a, b и c
    bool init(int n, int m, int punkt) noexcept
    {
        if (CheckInput(n, m, punkt)) {
            N = n;
            M = m;
            PUNKT = punkt;
            return true;
        }
        return false;
    }
    //инициализирует объект прямой другим объектом прямой
    void init(const Insertion& otherLine)
    {
        *this = otherLine;
    }
    void Display() const noexcept;
    void Read();
    //Геттеры
    unsigned long long getElem() const noexcept { return N; }
    unsigned char getSort() const noexcept { return M; }
    unsigned char getAction() const noexcept { return PUNKT; }
    // Сеттеры
    bool setElem(int n) {
        if (CheckInput(n, M, PUNKT)) {
            N = n;
            return true;
        }
        return false;
    }
    bool setSort(int m) {
        if (CheckInput(N, m, PUNKT)) {
            M = m;
            return true;
        }
        return false;
    }
    bool setAction(int punkt) {
        if (CheckInput(N, M, punkt)) {
            PUNKT = punkt;
            return true;
        }
        return false;
    }
    template <typename T>
    void insertionSort(T arr[], int n, int& pr, int& sr) {
        pr = 0;
        sr = 0;

        for (int i = 1; i < n; i++) {
            T key = arr[i];
            int j = i - 1;

            sr++;

            while (j >= 0 && arr[j] > key) {
                arr[j + 1] = arr[j];
                j--;
                sr++;
                pr++;
            }

            arr[j + 1] = key;
            pr++;
        }
    }
    template <typename T>
    void descendingSort(T arr[], int n, int& pr, int& sr) {
        pr = 0;
        sr = 0;

        for (int i = 1; i < n; i++) {
            T key = arr[i];
            int j = i - 1;
            sr++;

            while (j >= 0 && arr[j] < key) {
                arr[j + 1] = arr[j];
                j--;
                sr++;
                pr++;
            }

            arr[j + 1] = key;
            pr++;
        }
    }

    template <typename T>
    void printArray(T arr[], int n) {
        for (int i = 0; i < n; i++) {
            cout << arr[i] << " ";
        }
        cout << endl;
    }

    void ascendingFill(int arr[], int n) {
        for (int i = 0; i < n; i++) {
            arr[i] = i + 1;
        }
    }

    void descendingFill(int arr[], int n) {
        for (int i = 0; i < n; i++) {
            arr[i] = n - i;
        }
    }

    void zeroFill(int arr[], int n) {
        for (int i = 0; i < n; i++) {
            arr[i] = 0;
        }
    }

    void randomFill(int arr[], int n, int range) {
        srand(time(0));
        for (int i = 0; i < n; i++) {
            arr[i] = rand() % range;
        }
    }

    void manualFill(int arr[], int n) {
        for (int i = 0; i < n; i++) {
            cout << "Введите элемент массива " << i + 1 << ": ";
            cin >> arr[i];
        }
    }

    template <typename T>
    void fillArray(T arr[], int n, int punkt) {
        switch (punkt) {
        case 1:
            randomFill(arr, n, 500);
            break;
        case 2:
            zeroFill(arr, n);
            break;
        case 3:
            descendingFill(arr, n);
            break;
        case 4:
            ascendingFill(arr, n);
            break;
        case 5:
            manualFill(arr, n);
            break;
        }
    }

    void runInsertionSort(int arr[], int n, int m) {
        double totalPr = 0, totalSr = 0;
        
        for (int z = 1; z <= m; z++) {
            int pr, sr;
            double choice;
            cout << "Для упорядочивания элементов массива выберите в каком порядке вам нужна сортировка: " << endl;
            cin >> choice;
            if (choice == 1) {
                cout << "Возрастающая сортировка: ";
                insertionSort(arr, n, pr, sr);
            }
            if (choice == 2) {
                cout << "Убывающая сортировка: ";
                descendingSort(arr, n, pr, sr);
            }
            printArray(arr, n);
            totalPr += pr;
            totalSr += sr;
        }

        double peremsr = totalPr / m;
        double sravnsr = totalSr / m;

        cout << endl;
        cout << "Среднее количество перестановок для " << m << " сортировок: " << peremsr << endl;
        cout << "Среднее количество сравнений для " << m << " сортировок: " << sravnsr << endl;
    }

    string toString() const noexcept {
        return to_string(N) + " элементов " + to_string(M) + " сортировок " + to_string(PUNKT) + " действие";
    }

    bool CheckInput(int n, int m, int punkt) const noexcept {
        if ((n < 1) || (m < 1) || (punkt < 1) || (punkt > 5)) {
            return false;
        }
        return true;
    }
};

void greeting() 
{ 
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    cout << "||                                Добро пожаловать в программу сортировки вставками!                              ||" << endl;
    cout << "||   Эта программа предназначена для сортировки элементов в массиве с использованием метода сортировки вставками. ||" << endl;
    cout << "||   Метод сортировки вставками является простым и эффективным способом упорядочить элементы массива.             ||" << endl;
    cout << "||                          Надеемся, что вам понравится использование этой программы и                           ||" << endl;
    cout << "||                                она окажется полезной для ваших задач сортировки!                               || " << endl;
    cout << endl;
}

void drawHorizontalLine(int width) {
    for (int i = 0; i < width; i++) {
        cout << '-';
    }
    cout << endl;
}

void drawVerticalLine(int height) {
    cout << '|';
    for (int i = 0; i < height - 2; i++) {
        cout << ' ';
    }
    cout << '|' << endl;
}

void drawTable(int numRows, int numCols, int cellWidth) {
    // Получаем дескриптор консоли
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    // Задаем цвет шрифта
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    // Рассчитываем ширину строки таблицы
    int rowWidth = numCols * cellWidth + numCols + 6;
    // Рисуем верхнюю горизонтальную линию
    drawHorizontalLine(rowWidth);
    greeting();
    // Рисуем строки таблицы
    for (int i = 0; i < numRows; i++) {
        drawHorizontalLine(rowWidth);
    }
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
}
void defis(int i)
{
    for (int k = 0; k < i; k++)
        cout << '-';
}

struct SredniiZnacheniya {
    float sravn_p, perest_p, sravn_t, perest_t;
    int chislo_elem;
    float otlichie_znach_sr, otlichie_znach_per;
};

void vvod_znach_pract_teor(SredniiZnacheniya* s, int& chislo_tochek) {
    cout << "Сколько точек будет на графике?" << endl;
    cin >> chislo_tochek;

    for (int i = 0; i < chislo_tochek; i++) {
        cout << "Введите число элементов массива для получения " << i + 1 << "-й точки" << endl;
        cin >> s[i].chislo_elem;

        cout << "Введите среднее число сравнений, полученных практическим способом" << endl;
        cin >> s[i].sravn_p;

        cout << "Введите среднее число сравнений, полученных теоретическим способом" << endl;
        cin >> s[i].sravn_t;

        cout << "Введите среднее число перестановок, полученных практическим способом" << endl;
        cin >> s[i].perest_p;

        cout << "Введите среднее число перестановок, полученных теоретическим способом" << endl;
        cin >> s[i].perest_t;
    }
}

void sravnenie_p_t_analizov(SredniiZnacheniya* s, int chislo_tochek) {
    for (int i = 0; i < chislo_tochek; i++) {
        s[i].otlichie_znach_sr = (s[i].sravn_p - s[i].sravn_t) * 100 / s[i].sravn_p;
        s[i].otlichie_znach_per = (s[i].perest_p - s[i].perest_t) * 100 / s[i].perest_p;
    }
}

// Ввод с клавиатуры
void Insertion::Read()
{
    double n, m, punkt;
    do
    {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        SetConsoleTextAttribute(hConsole, BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_RED || FOREGROUND_GREEN);
        cout << "Введите количество элементов: " << endl;
        cin >> n;
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
        cout << "Введите количество сортировок: " << endl;
        cin >> m;
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        SetConsoleTextAttribute(hConsole, BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_RED || FOREGROUND_GREEN);
        cout << "Выберите действие: " << endl;
        cout << "1. Сгенерировать массив случайными числами" << endl;
        cout << "2. Заполнить массив нулями" << endl;
        cout << "3. Заполнить массив в убывающем порядке" << endl;
        cout << "4. Заполнить массив в возрастающем порядке" << endl;
        cout << "5. Ввести элементы массива вручную" << endl;
        cin >> punkt;
        SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
        SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    } while (!init(n, m, punkt));
}
// Вывод на экран
void Insertion::Display() const noexcept
{
    cout << toString() << endl;
}


int main()
{
    setlocale(LC_ALL, "Russian");
    // Получаем дескриптор консоли
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    // Задаем цвет шрифта
    SetConsoleTextAttribute(hConsole, BACKGROUND_GREEN );
    for (int i = 1; i < 2; i++)
    {
        //
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "     ";
        cout << endl;
        // 
        cout << "      <*>       ";
        defis(10 * i);
        cout << "           <*>             ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "                      ";
        cout << endl;
        //      
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "     ";
        cout << endl;
    }
    // Задаем количество строк и столбцов таблицы
    int numRows = 1;
    int numCols = 10;
    // Задаем ширину каждой ячейки
    int cellWidth = 10;
    // Рисуем таблицу
    drawTable(numRows, numCols, cellWidth);
    Insertion sort1;
    sort1.Read();
    sort1.Display();
    Insertion* Thesort = new Insertion;
    Insertion SortChecking;
    //Проверка метода init
    assert(!Thesort->init(0, 0, 0));
    assert(!Thesort->init(0, 0, 1));
    assert(!Thesort->init(10, 5, 0));
    assert(!Thesort->init(10, 5, 6));
    assert(!Thesort->init(0, 1, 5));
    assert(!Thesort->init(10, 0, 5));
    assert(Thesort->init(10, 5, 5));
    //Проверка работы метода CheckInput
    assert(!SortChecking.CheckInput(0, 0, 0));
    //Проверка метода toString
    SortChecking.setElem(10);
    SortChecking.setSort(5);
    SortChecking.setAction(1);
    assert(SortChecking.toString() == "10 элементов 5 сортировок 1 действие");
    int n = sort1.getElem();
    int m = sort1.getSort();
    int punkt = sort1.getAction();
    int arr[maxSize];
    assert(!(maxSize == 2001));
    sort1.fillArray(arr, n, punkt);
    cout << endl;
    sort1.printArray(arr, n);
    cout << endl;
    sort1.runInsertionSort(arr, n, m);
    cout << endl;
    cout << "Размер объекта: " << sizeof(sort1);
    cout << endl << endl;

    SetConsoleTextAttribute(hConsole, BACKGROUND_RED | BACKGROUND_GREEN | BACKGROUND_RED || FOREGROUND_GREEN);
    drawHorizontalLine(240);

    const int MAX_TOCHEK = 100;
    SredniiZnacheniya s[MAX_TOCHEK];
    int h3;

    vvod_znach_pract_teor(s, h3);
    sravnenie_p_t_analizov(s, h3);
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    SetConsoleTextAttribute(hConsole, FOREGROUND_GREEN | FOREGROUND_INTENSITY);
    cout << endl;
    cout << "==================" << endl;

    for (int j = 0; j < h3; j++) {
        cout << "Для числа элементов массива = " << s[j].chislo_elem << endl;
        cout << "Отличие практического среднего числа сравнений от теоретического составляет = " << s[j].otlichie_znach_sr << "%" << endl;
        cout << "Отличие практического среднего числа перестановок от теоретического составляет = " << s[j].otlichie_znach_per << "%" << endl;
        cout << "==================" << endl;
    }
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    SetConsoleTextAttribute(hConsole, BACKGROUND_BLUE);
    for (int i = 1; i < 2; i++)
    {
        //
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "     ";
        cout << endl;
        // 
        cout << "      <*>       ";
        defis(10 * i);
        cout << "           <*>             ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "                      ";
        cout << endl;
        //   
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "           <*>           ";
        defis(10 * i);
        cout << "     ";
    }
    SetConsoleTextAttribute(hConsole, FOREGROUND_RED | FOREGROUND_GREEN | FOREGROUND_BLUE);
    return 0;
}