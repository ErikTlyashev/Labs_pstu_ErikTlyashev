
#include <iostream>
#include <cstdio>
#include <cstring>
#include <windows.h>

using namespace std;

const int MAXLINE = 256;

// Создание первого файла
void createFile(const char* fname) {
    FILE* f = nullptr;

    if (fopen_s(&f, fname, "w") != 0) {
        cout << "Ошибка создания файла!\n";
        return;
    }

    const char* lines[10] = {
        "мама мыла раму мама\n",
        "осень пришла рано в наш город\n",
        "кот и пес гуляли и играли\n",
        "программирование на языке си плюс плюс\n",
        "ветер дует с северной стороны\n",
        "ананас сладкий апельсин и ананас\n",
        "сегодня солнечный теплый день\n",
        "барабан гремит громко на площади\n",
        "абракадабра слово повторилось абракадабра\n",
        "студенты успешно сдают лабораторную работу\n"
    };

    for (int i = 0; i < 10; i++) {
        fputs(lines[i], f);
    }

    fclose(f);
}

// Вывод файла
void printFile(const char* fname) {
    FILE* f = nullptr;

    if (fopen_s(&f, fname, "r") != 0) {
        cout << "Ошибка открытия файла!\n";
        return;
    }

    char buf[MAXLINE];
    int n = 1;

    while (fgets(buf, MAXLINE, f)) {
        cout << n++ << ": " << buf;
    }

    fclose(f);
}

// Проверка наличия одинаковых слов
bool hasTwoSameWords(const char* line) {
    char copy[MAXLINE];

    strcpy_s(copy, sizeof(copy), line);

    char* words[64];
    int count = 0;
    char* context = nullptr;

    char* word = strtok_s(copy, " \t\r\n.,!?;:", &context);

    while (word != nullptr && count < 64) {
        words[count++] = word;
        word = strtok_s(nullptr, " \t\r\n.,!?;:", &context);
    }

    for (int i = 0; i < count; i++) {
        for (int j = i + 1; j < count; j++) {
            if (strcmp(words[i], words[j]) == 0) {
                return true;
            }
        }
    }

    return false;
}

// Копирование подходящих строк
void copyMatchingLines(const char* f1, const char* f2) {
    FILE* in = nullptr;
    FILE* out = nullptr;

    if (fopen_s(&in, f1, "r") != 0) {
        cout << "Ошибка открытия первого файла!\n";
        return;
    }

    if (fopen_s(&out, f2, "w") != 0) {
        cout << "Ошибка создания второго файла!\n";
        fclose(in);
        return;
    }

    char buf[MAXLINE];

    while (fgets(buf, MAXLINE, in)) {
        if (hasTwoSameWords(buf)) {
            fputs(buf, out);
        }
    }

    fclose(in);
    fclose(out);
}

// Подсчёт букв А и а
int countLetterA(const char* word) {
    int count = 0;

    for (int i = 0; word[i] != '\0'; i++) {

        // Английские A и a
        if (word[i] == 'A' || word[i] == 'a') {
            count++;
        }

        // Русские А и а в UTF-8
        else if ((unsigned char)word[i] == 0xD0 &&
            ((unsigned char)word[i + 1] == 0x90 ||
                (unsigned char)word[i + 1] == 0xB0)) {
            count++;
            i++;
        }
    }

    return count;
}

// Поиск слова с максимальным количеством букв А
int findMaxAWord(const char* fname, char* bestWord, int& maxA) {
    FILE* f = nullptr;

    if (fopen_s(&f, fname, "r") != 0) {
        cout << "Ошибка открытия файла!\n";
        return 0;
    }

    char buf[MAXLINE];
    int wordNum = 0;
    int bestNum = 0;

    maxA = -1;

    char best[MAXLINE] = "";

    while (fgets(buf, MAXLINE, f)) {

        char* context = nullptr;
        char* word = strtok_s(buf, " \t\r\n.,!?;:", &context);

        while (word != nullptr) {
            wordNum++;

            int a = countLetterA(word);

            if (a > maxA) {
                maxA = a;
                bestNum = wordNum;

                strcpy_s(best, sizeof(best), word);
            }

            word = strtok_s(nullptr, " \t\r\n.,!?;:", &context);
        }
    }

    fclose(f);

    if (bestNum > 0) {
        strcpy_s(bestWord, MAXLINE, best);
    }

    return bestNum;
}

// Главная функция
int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    // Создаём первый файл
    createFile("F1.txt");

    cout << "Содержимое файла F1.txt:\n";
    printFile("F1.txt");

    // Копируем строки с одинаковыми словами
    copyMatchingLines("F1.txt", "F2.txt");

    cout << "\nСодержимое файла F2.txt:\n";
    printFile("F2.txt");

    // Ищем слово с максимальным количеством букв А
    char bestWord[MAXLINE] = "";
    int maxA = 0;

    int bestNum = findMaxAWord("F2.txt", bestWord, maxA);

    cout << "\nСлово с наибольшим количеством букв А:\n";

    if (bestNum > 0) {
        cout << "Номер слова: " << bestNum << "\n";
        cout << "Слово: " << bestWord << "\n";
        cout << "Количество букв А: " << maxA << "\n";
    }
    else {
        cout << "Подходящих слов нет!\n";
    }

    return 0;
}
