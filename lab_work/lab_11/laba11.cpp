#include <iostream>
#include <fstream>
#include <cstring>

using namespace std;

struct SNode {
    char* key;
    SNode* next;
};

struct DNode {
    char* key;
    DNode* prev;
    DNode* next;
};

char* copyStr(const char* str) {
    int len = strlen(str);
    char* res = new char[len + 1];
    memcpy(res, str, len + 1);
    return res;
}

SNode* createSNode(const char* str) {
    SNode* n = new SNode;
    n->key = copyStr(str);
    n->next = nullptr;
    return n;
}

void pushFrontS(SNode*& head, const char* str) {
    SNode* n = createSNode(str);
    n->next = head;
    head = n;
}

void pushBackS(SNode*& head, const char* str) {
    SNode* n = createSNode(str);
    if (!head) {
        head = n;
        return;
    }
    SNode* curr = head;
    while (curr->next) curr = curr->next;
    curr->next = n;
}

void insertAtS(SNode*& head, int idx, const char* str) {
    if (idx <= 0 || !head) {
        pushFrontS(head, str);
        return;
    }
    SNode* curr = head;
    for (int i = 0; i < idx - 1 && curr->next; i++) curr = curr->next;
    SNode* n = createSNode(str);
    n->next = curr->next;
    curr->next = n;
}

void insertBeforeS(SNode*& head, const char* target, const char* str) {
    if (!head) return;
    if (strcmp(head->key, target) == 0) {
        pushFrontS(head, str);
        return;
    }
    SNode* curr = head;
    while (curr->next && strcmp(curr->next->key, target) != 0) curr = curr->next;
    if (curr->next) {
        SNode* n = createSNode(str);
        n->next = curr->next;
        curr->next = n;
    }
}

void insertAfterS(SNode* head, const char* target, const char* str) {
    SNode* curr = head;
    while (curr && strcmp(curr->key, target) != 0) curr = curr->next;
    if (curr) {
        SNode* n = createSNode(str);
        n->next = curr->next;
        curr->next = n;
    }
}

void deleteKS(SNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    if (idx <= 0) {
        for (int i = 0; i < k && head; i++) {
            SNode* tmp = head;
            head = head->next;
            delete[] tmp->key;
            delete tmp;
        }
        return;
    }
    SNode* curr = head;
    for (int i = 0; i < idx - 1 && curr; i++) curr = curr->next;
    if (!curr) return;
    for (int i = 0; i < k && curr->next; i++) {
        SNode* tmp = curr->next;
        curr->next = tmp->next;
        delete[] tmp->key;
        delete tmp;
    }
}

void sortInsertionS(SNode*& head) {
    SNode* sorted = nullptr;
    SNode* curr = head;
    while (curr) {
        SNode* next = curr->next;
        if (!sorted || strcmp(curr->key, sorted->key) < 0) {
            curr->next = sorted;
            sorted = curr;
        } else {
            SNode* s = sorted;
            while (s->next && strcmp(s->next->key, curr->key) < 0) s = s->next;
            curr->next = s->next;
            s->next = curr;
        }
        curr = next;
    }
    head = sorted;
}

void doubleListS(SNode*& head) {
    if (!head) return;
    SNode* copyHead = nullptr;
    SNode* curr = head;
    while (curr) {
        pushBackS(copyHead, curr->key);
        curr = curr->next;
    }
    curr = head;
    while (curr->next) curr = curr->next;
    curr->next = copyHead;
}

void printS(SNode* head) {
    while (head) {
        cout << head->key << " ";
        head = head->next;
    }
    cout << endl;
}

void destroyS(SNode*& head) {
    while (head) {
        SNode* tmp = head;
        head = head->next;
        delete[] tmp->key;
        delete tmp;
    }
}

DNode* createDNode(const char* str) {
    DNode* n = new DNode;
    n->key = copyStr(str);
    n->prev = nullptr;
    n->next = nullptr;
    return n;
}

void pushFrontD(DNode*& head, DNode*& tail, const char* str) {
    DNode* n = createDNode(str);
    if (!head) {
        head = tail = n;
    } else {
        n->next = head;
        head->prev = n;
        head = n;
    }
}
void pushBackD(DNode*& head, DNode*& tail, const char* str) {
    DNode* n = createDNode(str);
    if (!tail) {
        head = tail = n;
    } else {
        tail->next = n;
        n->prev = tail;
        tail = n;
    }
}

void insertAtD(DNode*& head, DNode*& tail, int idx, const char* str) {
    if (idx <= 0 || !head) {
        pushFrontD(head, tail, str);
        return;
    }
    DNode* curr = head;
    for (int i = 0; i < idx - 1 && curr->next; i++) curr = curr->next;
    if (!curr->next) {
        pushBackD(head, tail, str);
        return;
    }
    DNode* n = createDNode(str);
    n->next = curr->next;
    n->prev = curr;
    curr->next->prev = n;
    curr->next = n;
}

void insertBeforeD(DNode*& head, DNode*& tail, const char* target, const char* str) {
    DNode* curr = head;
    while (curr && strcmp(curr->key, target) != 0) curr = curr->next;
    if (!curr) return;
    if (curr == head) {
        pushFrontD(head, tail, str);
        return;
    }
    DNode* n = createDNode(str);
    n->next = curr;
    n->prev = curr->prev;
    curr->prev->next = n;
    curr->prev = n;
}

void insertAfterD(DNode*& head, DNode*& tail, const char* target, const char* str) {
    DNode* curr = head;
    while (curr && strcmp(curr->key, target) != 0) curr = curr->next;
    if (!curr) return;
    if (curr == tail) {
        pushBackD(head, tail, str);
        return;
    }
    DNode* n = createDNode(str);
    n->prev = curr;
    n->next = curr->next;
    curr->next->prev = n;
    curr->next = n;
}

void deleteByKeyD(DNode*& head, DNode*& tail, const char* target) {
    DNode* curr = head;
    while (curr) {
        if (strcmp(curr->key, target) == 0) {
            if (curr->prev) curr->prev->next = curr->next;
            else head = curr->next;
            if (curr->next) curr->next->prev = curr->prev;
            else tail = curr->prev;
            delete[] curr->key;
            delete curr;
            return;
        }
        curr = curr->next;
    }
}

void deleteKD(DNode*& head, DNode*& tail, int idx, int k) {
    if (!head || k <= 0) return;
    DNode* curr = head;
    for (int i = 0; i < idx && curr; i++) curr = curr->next;
    for (int i = 0; i < k && curr; i++) {
        DNode* next = curr->next;
        if (curr->prev) curr->prev->next = curr->next;
        else head = curr->next;
        if (curr->next) curr->next->prev = curr->prev;
        else tail = curr->prev;
        delete[] curr->key;
        delete curr;
        curr = next;
    }
}

void sortInsertionD(DNode*& head, DNode*& tail) {
    DNode* sorted = nullptr;
    DNode* curr = head;
    while (curr) {
        DNode* next = curr->next;
        curr->prev = curr->next = nullptr;
        if (!sorted || strcmp(curr->key, sorted->key) < 0) {
            curr->next = sorted;
            if (sorted) sorted->prev = curr;
            sorted = curr;
        } else {
            DNode* s = sorted;
            while (s->next && strcmp(s->next->key, curr->key) < 0) s = s->next;
            curr->next = s->next;
            if (s->next) s->next->prev = curr;
            s->next = curr;
            curr->prev = s;
        }
        curr = next;
    }
    head = sorted;
    tail = sorted;
    while (tail && tail->next) tail = tail->next;
}

void doubleListD(DNode*& head, DNode*& tail) {
    if (!head) return;
    DNode* stop = tail;
    DNode* curr = head;
    while (true) {
        pushBackD(head, tail, curr->key);
        if (curr == stop) break;
        curr = curr->next;
    }
}

void printD(DNode* head) {
    while (head) {
        cout << head->key << " ";
        head = head->next;
    }
    cout << endl;
}

void destroyD(DNode*& head, DNode*& tail) {
    while (head) {
        DNode* tmp = head;
        head = head->next;
        delete[] tmp->key;
        delete tmp;
    }
    head = tail = nullptr;
}

void saveD(DNode* head, const char* filename) {
    ofstream file(filename);
    while (head){
        file << head->key << endl;
        head = head->next;
    }
    file.close();
}


void loadD(DNode*& head, DNode*& tail, const char* filename) {
    destroyD(head, tail);
    ifstream file(filename);
    char buf[256];
    while (file >> buf) pushBackD(head, tail, buf);
    file.close();
}

int main() {
    SNode* sHead = nullptr;
    DNode* dHead = nullptr;
    DNode* dTail = nullptr;

    int n;
    char buf[256], target[256];
    cin >> n;
    for (int i = 0; i < n; i++) {
        cin >> buf;
        pushBackS(sHead, buf);
        pushBackD(dHead, dTail, buf);
    }

    cout << "Однонаправленный: ";
    printS(sHead);
    cout << "Двунаправленный: ";
    printD(dHead);
    cout << endl;

    pushFrontS(sHead, "START");
    pushBackS(sHead, "END");
    insertAtS(sHead, 1, "IDX1");
    pushFrontD(dHead, dTail, "START");
    pushBackD(dHead, dTail, "END");
    insertAtD(dHead, dTail, 1, "IDX1");
    cout << "Однонаправленный: ";
    printS(sHead);
    cout << "Двунаправленный: ";
    printD(dHead);
    cout << endl;

    cout << "\nВведите элемент, до и после которого сделать вставку: ";
    cin >> target;
    insertBeforeS(sHead, target, "BEFORE");
    insertAfterS(sHead, target, "AFTER");
    insertBeforeD(dHead, dTail, target, "BEFORE");
    insertAfterD(dHead, dTail, target, "AFTER");
    cout << "Однонаправленный: ";
    printS(sHead);
    cout << "Двунаправленный: ";
    printD(dHead);

    int idx, k;
    cout << "\nВведите индекс и K для добавления: ";
    cin >> idx >> k;
    for (int i = 0; i < k; i++) {
        cout << "Новый элемент " << i + 1 << ": ";
        cin >> buf;
        insertAtS(sHead, idx + i, buf);
        insertAtD(dHead, dTail, idx + i, buf);
    }
    cout << "Однонаправленный: ";
    printS(sHead);
    cout << "Двунаправленный: ";
    printD(dHead);
}


    