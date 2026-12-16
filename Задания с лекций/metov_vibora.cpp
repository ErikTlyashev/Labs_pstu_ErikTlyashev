#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int n, min, m;

    cout << "Введите 5 (кол-во):" << endl;
    cin >> n;

    int a[5];

    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент массива:" << endl;
        cin >> a[i];
    }

    for (int i = 0; i < n - 1; i++)
    {
        min = a[i];
        m = i;

        for (int j = i; j < n; j++)
        {
            if (a[j] < min)
            {
                min = a[j];
                m = j;
            }
        }

        a[m] = a[i];
        a[i] = min;

        cout << "Шаг " << i + 1 << ": ";

        for (int k = 0; k < n; k++)
        {
            cout << a[k] << " ";
        }

        cout << endl;

    }

    cout << "Итоговый массив: ";

    for (int i = 0; i < n; i++)
    {
        cout << a[i] << " ";
    }

    return 0;
}