#include <iostream>
#include <string>
#include <windows.h>
#include <io.h>
#include <fcntl.h>
#include <algorithm>

using namespace std;

// Перевод заглавных букв в строчные
wchar_t toLowerRussian(wchar_t c) {
    if (c >= L'А' && c <= L'Я')
        return c + 32;

    if (c == L'Ё')
        return L'ё';

    if (c >= L'A' && c <= L'Z')
        return c + 32;

    return c;
}

// Проверка: является ли символ буквой
bool isLetter(wchar_t c) {
    return (c >= L'а' && c <= L'я') ||
        c == L'ё' ||
        (c >= L'a' && c <= L'z');
}

// Проверка палиндрома
bool isPalindrome(wstring s) {
    wstring text;

    for (wchar_t c : s) {
        c = toLowerRussian(c);

        if (isLetter(c))
            text += c;
    }

    wstring reversed = text;
    reverse(reversed.begin(), reversed.end());

    wcout << L"После обработки: " << text << endl;
    wcout << L"В обратном порядке: " << reversed << endl;

    return !text.empty() && text == reversed;
}

int main() {
    _setmode(_fileno(stdin), _O_U16TEXT);
    _setmode(_fileno(stdout), _O_U16TEXT);

    wstring s;

    wcout << L"Введите слово или предложение: ";
    getline(wcin, s);

    if (isPalindrome(s))
        wcout << L"Это палиндром!" << endl;
    else
        wcout << L"Это не палиндром!" << endl;

    return 0;
}