
#include <iostream>
#include <stack>
#include <string>
#include <clocale>
using namespace std;

int main() {

    setlocale(LC_ALL, "Russian");

    string s;
    cin >> s;

    stack<char> st;

    for (int i = 0; i < s.length(); i++) {

        // Если открывающая скобка
        if (s[i] == '(' || s[i] == '[' || s[i] == '{') {
            st.push(s[i]);
        }

        // Если закрывающая скобка
        else {
            if (st.empty()) {
                cout << "Неправильно";
                return 0;
            }

            char top = st.top();

            if ((s[i] == ')' && top == '(') ||
                (s[i] == ']' && top == '[') ||
                (s[i] == '}' && top == '{')) {

                st.pop();
            }
            else {
                cout << "Неправильно";
                return 0;
            }
        }
    }

    // Проверяем, остались ли открытые скобки
    if (st.empty()) {
        cout << "Правильно";
    }
    else {
        cout << "Неправильно";
    }

    return 0;
}
