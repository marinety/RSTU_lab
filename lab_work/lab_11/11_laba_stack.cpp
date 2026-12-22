#include <iostream>
#include <cstring>

using namespace std;

struct Node {
    char* data;
    Node* next;

    Node(const char* v) {
        data = new char[strlen(v) + 1];
        strcpy(data, v);
        next = nullptr;
    }
};

struct Stack {
    Node* top; 
    int size = 0;
    Stack() { top = nullptr; }

    void push(const char* n) {
        Node* temp = new Node(n);
        temp->next = top;
        top = temp;
        ++size;
    }

    void pop() {
        if (top == nullptr) return;
        Node* temp = top;
        top = top->next;
        delete[] temp->data;
        delete temp;
        --size;
    }

    char* pop_extract() {
        if (top == nullptr) return nullptr;
        Node* temp = top;
        char* str = temp->data;
        top = top->next;
        delete temp;
        --size;
        return str;
    }

    void couter() {
        Stack temp;
        while (size > 0) {
            char* s = pop_extract();
            cout << s << " ";
            temp.push(s);
            delete[] s;
        }
        cout << endl;
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }
    }
    // 1)
    void pushfront(const char* n) {
        push(n);
    }
    // 2)
    void pushback(const char* n) {
        Stack temp;
        while (size > 0) {
            char* s = pop_extract();
            temp.push(s);
            delete[] s;
        }
        push(n);
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }
    }
    // 3)
    void incert(int k, const char* n) {
        if (k < 0 || k > size) return;
        if (k == 0) { push(n); return; }

        Stack temp;
        for (int i = 0; i < k && size > 0; ++i) {
            char* s = pop_extract();
            temp.push(s);
            delete[] s;
        }
        push(n);
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 4)
    void insertBeforeValue(const char* target, const char* n) {
        Stack temp;
        while (size > 0) {
            char* s = pop_extract();
            if (strcmp(s, target) == 0) {
                push(s);
                push(n);
                delete[] s;
                break;
            }
            temp.push(s);
            delete[] s;
        }
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 5)
    void insertAfterValue(const char* target, const char* n) {
        Stack temp;
        while (size > 0) {
            char* s = pop_extract();
            temp.push(s);
            if (strcmp(s, target) == 0) {
                push(n);
                delete[] s;
                break;
            }
            delete[] s;
        }
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 6)
    void deleter(int col, int ind) {
        if (ind < 0 || ind >= size || col <= 0) return;
        Stack temp;
        for (int i = 0; i < ind && size > 0; ++i) {
            char* s = pop_extract();
            temp.push(s);
            delete[] s;
        }
        for (int i = 0; i < col && size > 0; ++i) {
            pop();
        }
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 7)
    void newelements(int k, int ind) {
        char n[100];
        for (int i = 0; i < k; ++i) {
            cout << "Введите строку " << i + 1 << ": ";
            cin >> n;
            incert(ind, n);
            ++ind;
        }
    }

    // 8)
    void sorter() {
        if (size <= 1) return;
        Stack sorted;
        int step = 1;

        while (size > 0) {
            char* cur = pop_extract();
            while (sorted.size > 0 && strcmp(sorted.top->data, cur) < 0) {
                char* s = sorted.pop_extract();
                push(s);
                delete[] s;
            }
            sorted.push(cur);
            delete[] cur;

            cout << "Шаг " << step++ << ": ";
            sorted.couter();
        }

        while (sorted.size > 0) {
            char* s = sorted.pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 9)
    void variant18(const char* del_key, int k) {
        Stack temp;
        while (size > 0) {
            char* s = pop_extract();
            if (strcmp(s, del_key) != 0) {
                temp.push(s);
            }
            delete[] s;
        }
        while (temp.size > 0) {
            char* s = temp.pop_extract();
            push(s);
            delete[] s;
        }

        char buf[100];
        for (int i = 0; i < k; ++i) {
            cout << "Введите строку для добавления в начало (" << i + 1 << "/" << k << "): ";
            cin >> buf;
            pushfront(buf);
        }
    }

    void del() {
        while (top != nullptr) pop();
    }
};

int main() {
    int k, ind, col;
    char str[100], target[100];

    cout << "Введите начальное количество элементов: ";
    cin >> k;
    Stack st;
    cout << "Ввод строк: ";
    for (int i = 0; i < k; ++i) {
        cin >> str;
        st.pushback(str); 
    }
    st.couter();

    cout << endl << "1. Добавление элемента в начало: ";
    cin >> str;
    st.pushfront(str);
    st.couter();

    cout << endl << "2. Добавление элемента в конец: ";
    cin >> str;
    st.pushback(str);
    st.couter();

    cout << endl << "3. Добавление элемента по индексу: ";
    cin >> ind >> str;
    st.incert(ind, str);
    st.couter();

    cout << endl << "4. Добавление элемента перед заданным значением: ";
    cin >> target >> str;
    st.insertBeforeValue(target, str);
    st.couter();

    cout << endl << "5. Добавление элемента после заданного значения: ";
    cin >> target >> str;
    st.insertAfterValue(target, str);
    st.couter();

    cout << endl << "6. Удаление K элементов: ";
    cin >> col >> ind;
    st.deleter(col, ind);
    st.couter();

    cout << endl << "7. Добавление K элементов: ";
    cin >> col >> ind;
    st.newelements(col, ind);
    st.couter();

    cout << endl << "8. Сортировка методом вставки:" << endl;
    st.sorter();

    cout << endl << "9. Вариант 18: ";
    cin >> target >> col;
    st.variant18(target, col);
    st.couter();

    st.del();
    return 0;
}
