
#include <iostream>
#include <windows.h>
using namespace std;

int main()
{
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);


    int n, j, Y, f;

    cout << "Введите 5 элементов: ";
    cin >> n;

    int a[5];
    for (int i = 0; i < n; i++)
    {
        cout << "Введите элемент массива: ";
        cin >> a[i];
    }

    cout << "\nИсходный массив: ";

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << "\n\nПошаговая сортировка:\n";
    for (int i = 1; i < n; i++)
    {
        Y = a[i];
        j = i - 1;
        f = 0;

        while (j >= 0 && f == 0)
        {
            if (a[j] > Y)
            {
                a[j + 1] = a[j];
                j--;
            }
            else
            {
                f = 1;
            }
        }

        a[j + 1] = Y;

        cout << "Шаг " << i << ": ";

        for (int k = 0; k < n; k++)
            cout << a[k] << " ";

        cout << endl;
    }

    cout << "\nОтсортированный массив: ";

    for (int i = 0; i < n; i++)
        cout << a[i] << " ";

    cout << endl;

    return 0;
}
