
#include <iostream>
#include <string>
#include <clocale>
using namespace std;

struct Node {
    char data;
    Node* next;
};

struct List {
    Node* head = nullptr;
};

void push(List& lst, char c) {
    Node* p = new Node;
    p->data = c;
    p->next = lst.head;
    lst.head = p;
}

void pop(List& lst) {
    if (lst.head != nullptr) {
        Node* p = lst.head;
        lst.head = lst.head->next;
        delete p;
    }
}

char getTop(List lst) {
    return lst.head->data;
}

bool isEmpty(List lst) {
    return lst.head == nullptr;
}

int main() {

    setlocale(LC_ALL, "Russian");

    string s;
    cin >> s;

    List lst;

    for (int i = 0; i < s.length(); i++) {

        if (s[i] == '(' || s[i] == '[' || s[i] == '{') {
            push(lst, s[i]);
        }
        else {
            if (isEmpty(lst)) {
                cout << "Неправильно";
                return 0;
            }

            char last = getTop(lst);

            if ((s[i] == ')' && last == '(') ||
                (s[i] == ']' && last == '[') ||
                (s[i] == '}' && last == '{')) {

                pop(lst);
            }
            else {
                cout << "Неправильно";
                return 0;
            }
        }
    }

    if (isEmpty(lst))
        cout << "Правильно";
    else
        cout << "Неправильно";

    while (!isEmpty(lst)) {
        pop(lst);
    }

    return 0;
}
