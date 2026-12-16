
#include <iostream>
#include <cstring>
#include <string>
#include <windows.h>

using namespace std;

// Формирование динамического массива строк
char** makeArray(int n) {

    char** arr = new char* [n];
    string buf;

    for (int i = 0; i < n; i++) {

        getline(cin, buf);

        arr[i] = new char[buf.length() + 1];

        strcpy_s(arr[i], buf.length() + 1, buf.c_str());
    }

    return arr;
}

// Печать массива строк
void printArray(char** arr, int n) {

    if (n == 0) {
        cout << "(массив пуст)" << endl;
        return;
    }

    for (int i = 0; i < n; i++) {
        cout << i + 1 << ") " << arr[i] << endl;
    }
}

// Удаление K первых строк
char** removeFirst(char** arr, int& n, int k) {

    int m = n - k;

    char** res = new char* [m];

    for (int i = 0; i < k; i++) {
        delete[] arr[i];
    }

    for (int i = k; i < n; i++) {
        res[i - k] = arr[i];
    }

    delete[] arr;

    n = m;

    return res;
}

// Освобождение памяти
void freeArray(char** arr, int n) {

    for (int i = 0; i < n; i++) {
        delete[] arr[i];
    }

    delete[] arr;
}

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);




    int n, k;

    cout << "Введите количество строк: ";
    cin >> n;

    if (!cin || n < 1) {
        cout << "Недопустимое количество строк!" << endl;
        return 1;
    }

    // Убираем Enter после ввода числа
    cin.ignore(1000, '\n');

    cout << "Введите " << n << " строк:" << endl;

    char** arr = makeArray(n);

    cout << "Введите K - сколько первых строк удалить: ";
    cin >> k;

    if (!cin || k < 0 || k > n) {
        cout << "Недопустимое значение K!" << endl;
        freeArray(arr, n);
        return 1;
    }

    cout << "\nИсходный массив:" << endl;
    printArray(arr, n);

    arr = removeFirst(arr, n, k);

    cout << "\nМассив после удаления "
        << k << " первых строк:" << endl;

    printArray(arr, n);

    freeArray(arr, n);

    return 0;
}
