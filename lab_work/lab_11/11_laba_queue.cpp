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

struct Queue {
    Node* head; 
    Node* tail; 
    int size = 0;

    Queue() { head = nullptr; tail = nullptr; }

    void push(const char* n) {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = temp;
            tail = head;
        } else {
            tail->next = temp;
            tail = temp;
        }
        ++size;
    }

    void pop() {
        if (head == nullptr) return;
        Node* temp = head;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete[] temp->data;
        delete temp;
        --size;
    }

    char* pop_extract() {
        if (head == nullptr) return nullptr;
        Node* temp = head;
        char* str = temp->data;
        head = head->next;
        if (head == nullptr) tail = nullptr;
        delete temp;
        --size;
        return str;
    }

    void couter() {
        int n = size;
        for (int i = 0; i < n; ++i) {
            char* s = pop_extract();
            cout << s << " ";
            push(s);
            delete[] s;
        }
        cout << endl;
    }

    // 1)
    void pushfront(const char* n) {
        int old_size = size;
        push(n);
        for (int i = 0; i < old_size; ++i) {
            char* s = pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 2)
    void pushback(const char* n) {
        push(n);
    }

    // 3)
    void incert(int k, const char* n) {
        if (k < 0 || k > size) return;
        if (k == 0) { pushfront(n); return; }
        if (k == size) { pushback(n); return; }

        int old_size = size;
        for (int i = 0; i < old_size; ++i) {
            if (i == k) push(n);
            char* s = pop_extract();
            push(s);
            delete[] s;
        }
    }

    // 4)
    void insertBeforeValue(const char* target, const char* n) {
        int old_size = size;
        bool inserted = false;
        for (int i = 0; i < old_size; ++i) {
            char* s = pop_extract();
            if (!inserted && strcmp(s, target) == 0) {
                push(n);
                inserted = true;
            }
            push(s);
            delete[] s;
        }
    }

    // 5)
    void insertAfterValue(const char* target, const char* n) {
        int old_size = size;
        bool inserted = false;
        for (int i = 0; i < old_size; ++i) {
            char* s = pop_extract();
            push(s);
            if (!inserted && strcmp(s, target) == 0) {
                push(n);
                inserted = true;
            }
            delete[] s;
        }
    }

    // 6)
    void deleter(int col, int ind) {
        if (ind < 0 || ind >= size || col <= 0) return;
        int old_size = size;
        for (int i = 0; i < old_size; ++i) {
            char* s = pop_extract();
            if (i < ind || i >= ind + col) {
                push(s);
            }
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
        Queue sorted;
        int step = 1;

        while (size > 0) {
            char* cur = pop_extract();
            int s_size = sorted.size;
            bool placed = false;

            for (int i = 0; i < s_size; ++i) {
                char* s = sorted.pop_extract();
                if (!placed && strcmp(cur, s) < 0) {
                    sorted.push(cur);
                    placed = true;
                }
                sorted.push(s);
                delete[] s;
            }
            if (!placed) sorted.push(cur);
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
        int old_size = size;
        for (int i = 0; i < old_size; ++i) {
            char* s = pop_extract();
            if (strcmp(s, del_key) != 0) {
                push(s);
            }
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
        while (head != nullptr) pop();
    }
};

int main() {
    int k, ind, col;
    char str[100], target[100];

    cout << "Введите начальное количество элементов: ";
    cin >> k;
    Queue q;
    cout << "Ввод строк: ";
    for (int i = 0; i < k; ++i) {
        cin >> str;
        q.pushback(str);
    }
    q.couter();

    cout << endl << "1. Добавление элемента в начало: ";
    cin >> str;
    q.pushfront(str);
    q.couter();

    cout << endl << "2. Добавление элемента в конец: ";
    cin >> str;
    q.pushback(str);
    q.couter();

    cout << endl << "3. Добавление элемента по индексу: ";
    cin >> ind >> str;
    q.incert(ind, str);
    q.couter();

    cout << endl << "4. Добавление элемента перед заданным значением: ";
    cin >> target >> str;
    q.insertBeforeValue(target, str);
    q.couter();

    cout << endl << "5. Добавление элемента после заданного значения: ";
    cin >> target >> str;
    q.insertAfterValue(target, str);
    q.couter();

    cout << endl << "6. Удаление K элементов: ";
    cin >> col >> ind;
    q.deleter(col, ind);
    q.couter();

    cout << endl << "7. Добавление K элементов: ";
    cin >> col >> ind;
    q.newelements(col, ind);
    q.couter();

    cout << endl << "8. Сортировка методом вставки:" << endl;
    q.sorter();

    cout << endl << "9. Вариант 18: ";
    cin >> target >> col;
    q.variant18(target, col);
    q.couter();

    q.del();
    return 0;
}
