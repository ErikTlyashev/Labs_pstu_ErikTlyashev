
#include <iostream>
#include <string>
#include <clocale>
using namespace std;

struct Stack {
    char data[1000];
    int top = -1;
};

void push(Stack& st, char c) {
    st.data[++st.top] = c;
}

void pop(Stack& st) {
    st.top--;
}

char getTop(Stack st) {
    return st.data[st.top];
}

bool isEmpty(Stack st) {
    return st.top == -1;
}

int main() {

    setlocale(LC_ALL, "Russian");

    string s;
    cin >> s;

    Stack st;

    for (int i = 0; i < s.length(); i++) {

        if (s[i] == '(' || s[i] == '[' || s[i] == '{') {
            push(st, s[i]);
        }
        else {
            if (isEmpty(st)) {
                cout << "Неправильно";
                return 0;
            }

            char last = getTop(st);

            if ((s[i] == ')' && last == '(') ||
                (s[i] == ']' && last == '[') ||
                (s[i] == '}' && last == '{')) {
                pop(st);
            }
            else {
                cout << "Неправильно";
                return 0;
            }
        }
    }

    if (isEmpty(st))
        cout << "Правильно";
    else
        cout << "Неправильно";

    return 0;
}
