#include <iostream>
#include <string>

using namespace std;

struct Node {
    string data;
    Node* next;
    Node* prev; 
    Node(string v) {
        data = v;
        next = nullptr;
        prev = nullptr;
    }
};

struct List {
    Node* head;
    Node* tail;
    int size = 0;

    List() { head = nullptr; tail = nullptr; }

    // 1)
    void pushfront(string n) {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = temp;
            tail = head;
        } else {
            temp->next = head;
            head->prev = temp;
            head = temp;
        }
        ++size;
    }

    // 2)
    void pushback(string n) {
        Node* temp = new Node(n);
        if (head == nullptr) {
            head = temp;
            tail = head;
        } else {
            tail->next = temp;
            temp->prev = tail;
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
            Node* temp = tail;
            tail = tail->prev;
            tail->next = nullptr;
            delete temp;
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
            head->prev = nullptr;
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
    void incert(int k, string n) {
        if (k == 0) {
            pushfront(n);
            return;
        }
        if (k == size) {
            pushback(n);
            return;
        }
        Node* cur = getAt(k);
        if (cur == nullptr) return;

        Node* temp = new Node(n);
        temp->next = cur;
        temp->prev = cur->prev;
        cur->prev->next = temp;
        cur->prev = temp;
        ++size;
    }

    // 4)
    void insertBeforeValue(string target, string n) {
        Node* cur = head;
        while (cur != nullptr && cur->data != target) {
            cur = cur->next;
        }
        if (cur == nullptr) return;

        if (cur == head) {
            pushfront(n);
            return;
        }
        Node* temp = new Node(n);
        temp->next = cur;
        temp->prev = cur->prev;
        cur->prev->next = temp;
        cur->prev = temp;
        ++size;
    }

    // 5)
    void insertAfterValue(string target, string n) {
        Node* cur = head;
        while (cur != nullptr && cur->data != target) {
            cur = cur->next;
        }
        if (cur == nullptr) return;

        if (cur == tail) {
            pushback(n);
            return;
        }
        Node* temp = new Node(n);
        temp->prev = cur;
        temp->next = cur->next;
        cur->next->prev = temp;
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

        Node* cur = getAt(ind);
        for (int i = 0; i < col && cur != nullptr; ++i) {
            Node* next_node = cur->next;
            if (cur->prev != nullptr) cur->prev->next = cur->next;
            else head = cur->next;

            if (cur->next != nullptr) cur->next->prev = cur->prev;
            else tail = cur->prev;

            delete cur;
            --size;
            cur = next_node;
        }
    }

    // 7)
    void newelements(int k, int ind) {
        string n;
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
        Node* cur = head->next;
        int step = 1;
        while (cur != nullptr) {
            Node* next_node = cur->next;
            string key = cur->data;
            Node* scan = cur->prev;
            while (scan != nullptr && scan->data > key) {
                scan->next->data = scan->data;
                scan = scan->prev;
            }
            if (scan == nullptr) head->data = key;
            else scan->next->data = key;

            cout << "Шаг " << step++ << ": ";
            couter();
            cur = next_node;
        }
    }

    // 9)
    void variant18(string del_key, int k) {
        Node* cur = head;
        while (cur != nullptr) {
            Node* next_node = cur->next;
            if (cur->data == del_key) {
                if (cur->prev != nullptr) cur->prev->next = cur->next;
                else head = cur->next;

                if (cur->next != nullptr) cur->next->prev = cur->prev;
                else tail = cur->prev;

                delete cur;
                --size;
            }
            cur = next_node;
        }
        string buf;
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
    string str, target;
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

    cout << endl << "9. Удалить элемент с заданным ключом + добавить K элементов в начало: ";
    cin >> target >> col;
    list.variant18(target, col);
    list.couter();

    list.del();
    return 0;
}
