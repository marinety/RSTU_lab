#include <iostream>
#include <cstring>
using namespace std;

struct DNode {
    char* key;
    DNode* next;
    DNode* prev;
};

char* makeStr(const char* text) {
    int len = strlen(text);
    char* s = new char[len + 1];
    for (int i = 0; i <= len; i++) {
        s[i] = text[i];
    }
    return s;
}

void printList(DNode* first) {
    if (first == NULL) {
        cout << "Список пустой" << endl;
        return;
    }
    DNode* p = first;
    while (p != NULL) {
        cout << p->key << " <-> ";
        p = p->next;
    }
    cout << "NULL" << endl;
}

void pushFront(DNode*& first, const char* val) {
    DNode* p = new DNode;
    p->key = makeStr(val);
    p->prev = NULL;
    p->next = first;
    if (first != NULL) first->prev = p;
    first = p;
}

void pushBack(DNode*& first, const char* val) {
    DNode* p = new DNode;
    p->key = makeStr(val);
    p->next = NULL;
    p->prev = NULL;
    if (first == NULL) {
        first = p;
        return;
    }
    DNode* cur = first;
    while (cur->next != NULL) cur = cur->next;
    cur->next = p;
    p->prev = cur;
}

void insertAt(DNode*& first, int idx, const char* val) {
    if (idx <= 0 || first == NULL) {
        pushFront(first, val);
        return;
    }
    DNode* cur = first;
    for (int i = 0; i < idx - 1 && cur->next != NULL; i++) {
        cur = cur->next;
    }
    DNode* p = new DNode;
    p->key = makeStr(val);
    p->next = cur->next;
    p->prev = cur;
    if (cur->next != NULL) cur->next->prev = p;
    cur->next = p;
}

void insertBefore(DNode*& first, const char* target, const char* val) {
    DNode* cur = first;
    while (cur != NULL && strcmp(cur->key, target) != 0) cur = cur->next;
    if (cur == NULL) return;
    if (cur == first) {
        pushFront(first, val);
        return;
    }
    DNode* p = new DNode;
    p->key = makeStr(val);
    p->next = cur;
    p->prev = cur->prev;
    cur->prev->next = p;
    cur->prev = p;
}

void insertAfter(DNode* first, const char* target, const char* val) {
    DNode* cur = first;
    while (cur != NULL && strcmp(cur->key, target) != 0) cur = cur->next;
    if (cur == NULL) return;
    DNode* p = new DNode;
    p->key = makeStr(val);
    p->next = cur->next;
    p->prev = cur;
    if (cur->next != NULL) cur->next->prev = p;
    cur->next = p;
}

void deleteByKey(DNode*& first, const char* target) {
    DNode* cur = first;
    while (cur != NULL && strcmp(cur->key, target) != 0) cur = cur->next;
    if (cur == NULL) {
        cout << "Элемент не найден" << endl;
        return;
    }
    if (cur->prev != NULL) cur->prev->next = cur->next;
    else first = cur->next;

    if (cur->next != NULL) cur->next->prev = cur->prev;

    delete[] cur->key;
    delete cur;
}

void eraseK(DNode*& first, int idx, int k) {
    DNode* cur = first;
    for (int i = 0; i < idx && cur != NULL; i++) cur = cur->next;
    for (int i = 0; i < k && cur != NULL; i++) {
        DNode* nxt = cur->next;
        if (cur->prev != NULL) cur->prev->next = cur->next;
        else first = cur->next;
        if (cur->next != NULL) cur->next->prev = cur->prev;
        delete[] cur->key;
        delete cur;
        cur = nxt;
    }
}

void insertK(DNode*& first, int idx, int k) {
    char buf[100];
    for (int i = 0; i < k; i++) {
        cout << "Строка " << i + 1 << " для вставки: ";
        cin.getline(buf, 100);
        insertAt(first, idx + i, buf);
    }
}

void insertionSort(DNode*& first) {
    DNode* sorted = NULL;
    DNode* cur = first;
    while (cur != NULL) {
        DNode* next = cur->next;
        cur->prev = NULL;
        cur->next = NULL;

        if (sorted == NULL || strcmp(cur->key, sorted->key) < 0) {
            cur->next = sorted;
            if (sorted != NULL) sorted->prev = cur;
            sorted = cur;
        } else {
            DNode* s = sorted;
            while (s->next != NULL && strcmp(s->next->key, cur->key) < 0) {
                s = s->next;
            }
            cur->next = s->next;
            if (s->next != NULL) s->next->prev = cur;
            s->next = cur;
            cur->prev = s;
        }
        cur = next;
    }
    first = sorted;
}

void clearList(DNode*& first) {
    while (first != NULL) {
        DNode* tmp = first;
        first = first->next;
        delete[] tmp->key;
        delete tmp;
    }
}

int main() {

    DNode* list = NULL;
    int n, idx, k;
    char buf[100], target[100];

    cout << "Введите начальное количество элементов: ";
    cin >> n;
    cin.ignore();

    for (int i = 0; i < n; i++) {
        cout << "Элемент " << i + 1 << " : ";
        cin.getline(buf, 100);
        pushBack(list, buf);
    }

    cout << "\n 1. Исходный список " << endl;
    printList(list);

    pushFront(list, "first");
    pushBack(list, "last");
    insertAt(list, 2, "mid");

    cout << "\n 2. После вставки в начало ('first'), конец ('last') и по индексу 2 ('mid') " << endl;
    printList(list);

    insertBefore(list, "mid", "before");
    insertAfter(list, "mid", "after");

    cout << "\n 3. После вставки ПЕРЕД и ПОСЛЕ элемента 'mid' " << endl;
    printList(list);

    cout << "\nВведите индекс и количество K для удаления и вставки: ";
    cin >> idx >> k;
    cin.ignore();

    eraseK(list, idx, k);
    cout << "После удаления K элементов с индекса " << idx << ":" << endl;
    printList(list);

    insertK(list, idx, k);
    cout << "После добавления K элементов с индекса " << idx << ":" << endl;
    printList(list);

    cout << "\n Введите ключ для удаления: ";
    cin.getline(target, 100);
    deleteByKey(list, target);
    cout << "После удаления по ключу: ";
    printList(list);

    cout << " Сколько элементов (K) добавить в начало списка? ";
    cin >> k;
    cin.ignore();
    for (int i = 0; i < k; i++) {
        cout << "В начало " << i + 1 << ": ";
        cin.getline(buf, 100);
        pushFront(list, buf);
    }
    cout << "После добавления K элементов в начало: ";
    printList(list);

    insertionSort(list);
    cout << "\n 6. После сортировки методом вставки (по возрастанию) " << endl;
    printList(list);

    clearList(list);
    cout << "\n 7. После удаления списка " << endl;
    printList(list);

    return 0;
}
