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

struct List {
    Node* head;
    Node* tail;
    int size = 0;

    List() { head = nullptr; tail = nullptr; }

    // 1)
    void pushfront(const char* n) {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = temp;
            tail = head;
        } else {
            temp->next = head;
            head = temp;
        }
        ++size;
    }

    // 2)
    void pushback(const char* n) {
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

    void popback() {
        if (head == nullptr) return;
        else if (head->next == nullptr) {
            delete head;
            head = nullptr;
            tail = nullptr;
            size = 0;
        } else {
            Node* temp = head;
            while (temp->next != tail) temp = temp->next;
            delete temp->next;
            tail = temp;
            tail->next = nullptr;
            --size;
        }
    }

    void popfront() {
        if (head == nullptr) return;
        else if (head->next == nullptr) {
            delete head;
            head = nullptr;
            tail = nullptr;
            size = 0;
        } else {
            Node* temp = head;
            head = temp->next;
            delete temp;
            --size;
        }
    }

    Node* getAt(int k) {
        if (k < 0 || k >= size) return nullptr;
        Node* temp = head;
        int i = 0;
        while (i < k) {
            temp = temp->next;
            ++i;
        }
        return temp;
    }

    // 3)
    void incert(int k, const char* n) {
        if (k == 0) {
            pushfront(n);
            return;
        }
        if (k == size) {
            pushback(n);
            return;
        }
        Node* element = getAt(k - 1);
        if (element == nullptr) return;

        Node* temp = new Node(n);
        temp->next = element->next;
        element->next = temp;
        ++size;
    }

    // 4)
    void insertBeforeValue(const char* target, const char* n) {
        if (head == nullptr) return;
        if (strcmp(head->data, target) == 0) {
            pushfront(n);
            return;
        }
        Node* prev = head;
        while (prev->next != nullptr && strcmp(prev->next->data, target) != 0) {
            prev = prev->next;
        }
        if (prev->next == nullptr) return;

        Node* temp = new Node(n);
        temp->next = prev->next;
        prev->next = temp;
        ++size;
    }

    // 5)
    void insertAfterValue(const char* target, const char* n) {
        Node* cur = head;
        while (cur != nullptr && strcmp(cur->data, target) != 0) {
            cur = cur->next;
        }
        if (cur == nullptr) return;

        if (cur == tail) {
            pushback(n);
            return;
        }
        Node* temp = new Node(n);
        temp->next = cur->next;
        cur->next = temp;
        ++size;
    }

    void couter() {
        for (Node* i = head; i != nullptr; i = i->next) {
            cout << i->data << " ";
        }
        cout << endl;
    }

    // 6)
    void deleter(int col, int ind) {
        if (ind < 0 || ind >= size || col <= 0) return;

        if (ind == 0) {
            for (int i = 0; i < col && head != nullptr; ++i) popfront();
            return;
        }
        Node* start = getAt(ind - 1);
        for (int i = 0; i < col && start->next != nullptr; ++i) {
            Node* todel = start->next;
            start->next = todel->next;
            if (todel == tail) tail = start;
            delete todel;
            --size;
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
        if (head == nullptr || head->next == nullptr) return;
        
        char** m = new char*[size];
        int idx = 0;
        for (Node* i = head; i != nullptr; i = i->next) {
            m[idx++] = i->data;
        }

        for (int i = 1; i < size; ++i) {
            char* key = m[i];
            int j = i - 1;
            while (j >= 0 && strcmp(m[j], key) > 0) {
                m[j + 1] = m[j];
                j--;
            }
            m[j + 1] = key;

            cout << "Шаг " << i << ": ";
            for (int p = 0; p < size; ++p) cout << m[p] << " ";
            cout << endl;
        }

        idx = 0;
        for (Node* i = head; i != nullptr; i = i->next) {
            i->data = m[idx++];
        }
        delete[] m;
    }

    // 9)
    void variant18(const char* del_key, int k) {
        while (head != nullptr && strcmp(head->data, del_key) == 0) {
            popfront();
        }
        Node* cur = head;
        while (cur != nullptr && cur->next != nullptr) {
            if (strcmp(cur->next->data, del_key) == 0) {
                Node* todel = cur->next;
                cur->next = todel->next;
                if (todel == tail) tail = cur;
                delete todel;
                --size;
            } else {
                cur = cur->next;
            }
        }

        char buf[100];
        for (int i = 0; i < k; ++i) {
            cout << "Введите строку для добавления в начало (" << i + 1 << "/" << k << "): ";
            cin >> buf;
            pushfront(buf);
        }
    }

    void del() {
        while (head != nullptr) popback();
        head = nullptr;
        tail = nullptr;
        size = 0;
    }
};

int main() {
    int k, ind, col;
    char str[100], target[100];
    cin >> k;
    List list;
    cout << "Ввод строк: ";
    for (int i = 0; i < k; ++i) {
        cin >> str;
        list.pushback(str);
    }
    list.couter();

    cout << endl << "1. Добавление элемента в начало: ";
    cin >> str;
    list.pushfront(str);
    list.couter();

    cout << endl << "2. Добавление элемента в конец: ";
    cin >> str;
    list.pushback(str);
    list.couter();

    cout << endl << "3. Добавление элемента по индексу: ";
    cin >> ind >> str;
    list.incert(ind, str);
    list.couter();

    cout << endl << "4. Добавление элемента перед заданным значением: ";
    cin >> target >> str;
    list.insertBeforeValue(target, str);
    list.couter();

    cout << endl << "5. Добавление элемента после заданного значения: ";
    cin >> target >> str;
    list.insertAfterValue(target, str);
    list.couter();

    cout << endl << "6. Удаление K элементов: ";
    cin >> col >> ind;
    list.deleter(col, ind);
    list.couter();

    cout << endl << "7. Добавление K элементов: ";
    cin >> col >> ind;
    list.newelements(col, ind);
    list.couter();

    cout << endl << "8. Сортировка методом вставки:" << endl;
    list.sorter();

    cout << endl << "9. ключ для удаления и K элементов в начала: ";
    cin >> target >> col;
    list.variant18(target, col);
    list.couter();

    list.del();
    return 0;
}
