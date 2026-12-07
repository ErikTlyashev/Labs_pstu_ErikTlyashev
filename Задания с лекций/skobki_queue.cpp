
#include <iostream>
#include <string>
#include <clocale>
using namespace std;

struct Queue {
    char data[1000];
    int front = 0;
    int rear = 0;
};

void push(Queue& q, char c) {
    q.data[q.rear++] = c;
}

void pop(Queue& q) {
    q.front++;
}

char getFront(Queue q) {
    return q.data[q.front];
}

bool isEmpty(Queue q) {
    return q.front == q.rear;
}

bool check(string s) {
    Queue q;

    for (int i = 0; i < s.length(); i++) {
        push(q, s[i]);
    }

    bool changed = true;

    while (changed) {
        changed = false;

        Queue temp;

        while (!isEmpty(q)) {
            char c = getFront(q);
            pop(q);

            if (!isEmpty(q)) {
                char next = getFront(q);

                if ((c == '(' && next == ')') ||
                    (c == '[' && next == ']') ||
                    (c == '{' && next == '}')) {

                    pop(q);
                    changed = true;
                    continue;
                }
            }

            push(temp, c);
        }

        q = temp;
    }

    return isEmpty(q);
}

int main() {

    setlocale(LC_ALL, "Russian");

    string s;
    cin >> s;

    if (check(s))
        cout << "Правильно";
    else
        cout << "Неправильно";

    return 0;
}
