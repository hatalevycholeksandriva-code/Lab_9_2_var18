#include <iostream>
#include <string>
#include <iomanip>
#include <Windows.h>
#include <algorithm>

using namespace std;

enum Specialty { CS, INFORMATICS, MATH_ECON, PHYS_INF, LABOR };

struct Student
{
    string prizv;
    int kurs;
    Specialty spec;
    int physics;
    int math;
    union
    {
        int programming;
        int numerical_methods;
        int pedagogy;
    };
};

void Create(Student* p, const int N);
void Print(Student* p, const int N);
void SortPhysical(Student* p, const int N);
void SortIndex(Student* p, const int N, int* index);
bool BinarySearch(Student* p, int* index, const int N, const string& prizv, int kurs, Specialty spec);

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int N;
    cout << "Введіть кількість студентів: ";
    cin >> N;

    Student* p = new Student[N];
    Create(p, N);

    cout << endl << "Початковий масив:" << endl;
    Print(p, N);

    SortPhysical(p, N);
    cout << endl << "Після фізичного впорядкування:" << endl;
    Print(p, N);

    int* index = new int[N];
    for (int i = 0; i < N; i++) index[i] = i;
    SortIndex(p, N, index);
    cout << endl << "Індексне впорядкування (індекси):" << endl;
    for (int i = 0; i < N; i++)
        cout << index[i] << " ";
    cout << endl;

    string searchPrizv;
    int searchKurs;
    int searchSpec;
    cout << endl << "Бінарний пошук:" << endl;
    cout << "Прізвище: ";
    cin.ignore();
    getline(cin, searchPrizv);
    cout << "Курс: ";
    cin >> searchKurs;
    cout << "Спеціальність (0-CS ... 4-Труд): ";
    cin >> searchSpec;

    bool found = BinarySearch(p, index, N, searchPrizv, searchKurs, (Specialty)searchSpec);
    cout << (found ? "Студент знайдений" : "Студент не знайдений") << endl;

    delete[] p;
    delete[] index;
    return 0;
}

void Create(Student* p, const int N)
{
    int spec;
    for (int i = 0; i < N; i++)
    {
        cout << "Студент № " << i + 1 << ":" << endl;
        cin.get();
        cin.sync();
        cout << "  прізвище: ";
        getline(cin, p[i].prizv);
        cout << "  курс: ";
        cin >> p[i].kurs;
        cout << "  спеціальність (0-CS, 1-Інформатика, 2-Мат+Екон, 3-Фіз+Інф, 4-Труд): ";
        cin >> spec;
        p[i].spec = (Specialty)spec;
        cout << "  фізика: ";
        cin >> p[i].physics;
        cout << "  математика: ";
        cin >> p[i].math;
        switch (p[i].spec)
        {
        case CS: cout << "  програмування: "; cin >> p[i].programming; break;
        case INFORMATICS: cout << "  чисельні методи: "; cin >> p[i].numerical_methods; break;
        default: cout << "  педагогіка: "; cin >> p[i].pedagogy; break;
        }
        cout << endl;
    }
}

void Print(Student* p, const int N)
{
    cout << "==============================================================" << endl;
    cout << "| № | Прізвище     | Курс | Спеціальність | Фіз | Мат | 3-й |" << endl;
    cout << "==============================================================" << endl;
    for (int i = 0; i < N; i++)
    {
        cout << "| " << setw(2) << i + 1 << " | " << left << setw(12) << p[i].prizv
             << " | " << setw(4) << p[i].kurs << " | ";
        switch (p[i].spec)
        {
        case CS: cout << setw(13) << "КН"; break;
        case INFORMATICS: cout << setw(13) << "Інформатика"; break;
        case MATH_ECON: cout << setw(13) << "Мат+Екон"; break;
        case PHYS_INF: cout << setw(13) << "Фіз+Інф"; break;
        case LABOR: cout << setw(13) << "Труд"; break;
        }
        cout << " | " << setw(3) << p[i].physics << " | " << setw(3) << p[i].math << " | ";
        int third = (p[i].spec == CS) ? p[i].programming :
                    (p[i].spec == INFORMATICS) ? p[i].numerical_methods : p[i].pedagogy;
        cout << setw(3) << third << " |" << endl;
    }
    cout << "==============================================================" << endl;
}

void SortPhysical(Student* p, const int N)
{
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if ((p[j].spec > p[j + 1].spec) ||
                (p[j].spec == p[j + 1].spec && p[j].prizv < p[j + 1].prizv) ||
                (p[j].spec == p[j + 1].spec && p[j].prizv == p[j + 1].prizv && p[j].kurs > p[j + 1].kurs))
                swap(p[j], p[j + 1]);
}

void SortIndex(Student* p, const int N, int* index)
{
    for (int i = 0; i < N - 1; i++)
        for (int j = 0; j < N - i - 1; j++)
            if ((p[index[j]].spec > p[index[j + 1]].spec) ||
                (p[index[j]].spec == p[index[j + 1]].spec && p[index[j]].prizv < p[index[j + 1]].prizv) ||
                (p[index[j]].spec == p[index[j + 1]].spec && p[index[j]].prizv == p[index[j + 1]].prizv && p[index[j]].kurs > p[index[j + 1]].kurs))
                swap(index[j], index[j + 1]);
}

bool BinarySearch(Student* p, int* index, const int N, const string& prizv, int kurs, Specialty spec)
{
    int left = 0, right = N - 1;
    while (left <= right)
    {
        int mid = (left + right) / 2;
        Student& s = p[index[mid]];
        if (s.spec == spec && s.prizv == prizv && s.kurs == kurs)
            return true;
        if (s.spec < spec || (s.spec == spec && s.prizv > prizv) ||
            (s.spec == spec && s.prizv == prizv && s.kurs < kurs))
            left = mid + 1;
        else
            right = mid - 1;
    }
    return false;
}
