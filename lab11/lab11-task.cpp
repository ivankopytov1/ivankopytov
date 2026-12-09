#include <iostream>
#include <locale.h>

using namespace std;

// Узел однонаправленного списка
struct SNode {
    int data;
    SNode* next;
};

// Узел двунаправленного списка
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

// ОДНОНАПРАВЛЕННЫЙ СПИСОК

SNode* createSList(const int* arr, int n) {
    SNode* head = nullptr;
    SNode* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        SNode* node = new SNode{arr[i], nullptr};
        if (!head) {
            head = tail = node;
        } else {
            tail->next = node;
            tail = node;
        }
    }
    return head;
}

void printSList(SNode* head, const char* title) {
    cout << title << ": ";
    if (!head) {
        cout << "Список пуст\n";
        return;
    }
    SNode* cur = head;
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "\n";
}

// 2. Добавление в начало, конец, по индексу
void pushFrontS(SNode*& head, int val) {
    head = new SNode{val, head};
}

void pushBackS(SNode*& head, int val) {
    SNode* node = new SNode{val, nullptr};
    if (!head) {
        head = node;
        return;
    }
    SNode* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
}

void insertAtS(SNode*& head, int idx, int val) {
    if (idx <= 0 || !head) {
        pushFrontS(head, val);
        return;
    }
    SNode* cur = head;
    for (int i = 0; i < idx - 1 && cur->next; ++i) cur = cur->next;
    cur->next = new SNode{val, cur->next};
}

// 3. Добавление перед заданным элементом и после заданного элемента
void insertBeforeValS(SNode*& head, int target, int val) {
    if (!head) return;
    if (head->data == target) {
        pushFrontS(head, val);
        return;
    }
    SNode* cur = head;
    while (cur->next && cur->next->data != target) cur = cur->next;
    if (cur->next) {
        cur->next = new SNode{val, cur->next};
    }
}

void insertAfterValS(SNode* head, int target, int val) {
    SNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (cur) {
        cur->next = new SNode{val, cur->next};
    }
}

// 4. Удалить и добавить k элементов, начиная с заданного индекса
void deleteKFromS(SNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    if (idx <= 0) {
        while (head && k > 0) {
            SNode* tmp = head;
            head = head->next;
            delete tmp;
            --k;
        }
        return;
    }
    SNode* prev = head;
    for (int i = 0; i < idx - 1 && prev->next; ++i) prev = prev->next;
    while (prev->next && k > 0) {
        SNode* tmp = prev->next;
        prev->next = tmp->next;
        delete tmp;
        --k;
    }
}

void insertKFromS(SNode*& head, int idx, int k, const int* vals) {
    for (int i = 0; i < k; ++i) {
        insertAtS(head, idx + i, vals[i]);
    }
}

// Вариант 7: удалить первый элемент, добавить элемент в конец
void popFrontS(SNode*& head) {
    if (!head) return;
    SNode* tmp = head;
    head = head->next;
    delete tmp;
}

// 6. Сортировка методом вставки по возрастанию
void insertionSortS(SNode*& head) {
    SNode* sorted = nullptr;
    SNode* cur = head;
    while (cur) {
        SNode* next = cur->next;
        if (!sorted || cur->data < sorted->data) {
            cur->next = sorted;
            sorted = cur;
        } else {
            SNode* s = sorted;
            while (s->next && s->next->data <= cur->data) s = s->next;
            cur->next = s->next;
            s->next = cur;
        }
        cur = next;
    }
    head = sorted;
}

// 7. Удаление списка
void clearSList(SNode*& head) {
    while (head) {
        SNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

// ДВУНАПРАВЛЕННЫЙ СПИСОК 

DNode* createDList(const int* arr, int n) {
    DNode* head = nullptr;
    DNode* tail = nullptr;
    for (int i = 0; i < n; ++i) {
        DNode* node = new DNode{arr[i], tail, nullptr};
        if (!head) head = node;
        else tail->next = node;
        tail = node;
    }
    return head;
}

void printDList(DNode* head, const char* title) {
    cout << title << ": ";
    if (!head) {
        cout << "Список пуст\n";
        return;
    }
    DNode* cur = head;
    while (cur) {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << "\n";
}

// 2. Добавление в начало, конец, по индексу
void pushFrontD(DNode*& head, int val) {
    DNode* node = new DNode{val, nullptr, head};
    if (head) head->prev = node;
    head = node;
}

void pushBackD(DNode*& head, int val) {
    if (!head) {
        pushFrontD(head, val);
        return;
    }
    DNode* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = new DNode{val, cur, nullptr};
}

void insertAtD(DNode*& head, int idx, int val) {
    if (idx <= 0 || !head) {
        pushFrontD(head, val);
        return;
    }
    DNode* cur = head;
    for (int i = 0; i < idx - 1 && cur->next; ++i) cur = cur->next;
    DNode* node = new DNode{val, cur, cur->next};
    if (cur->next) cur->next->prev = node;
    cur->next = node;
}

// 3. Добавление перед заданным элементом и после заданного элемента
void insertBeforeValD(DNode*& head, int target, int val) {
    DNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (!cur) return;
    if (!cur->prev) {
        pushFrontD(head, val);
        return;
    }
    DNode* node = new DNode{val, cur->prev, cur};
    cur->prev->next = node;
    cur->prev = node;
}

void insertAfterValD(DNode* head, int target, int val) {
    DNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (!cur) return;
    DNode* node = new DNode{val, cur, cur->next};
    if (cur->next) cur->next->prev = node;
    cur->next = node;
}

// 4. Удалить и добавить k элементов, начиная с заданного индекса
void deleteKFromD(DNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    DNode* cur = head;
    for (int i = 0; i < idx && cur; ++i) cur = cur->next;
    while (cur && k > 0) {
        DNode* nxt = cur->next;
        if (cur->prev) cur->prev->next = cur->next;
        else head = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        delete cur;
        cur = nxt;
        --k;
    }
}

void insertKFromD(DNode*& head, int idx, int k, const int* vals) {
    for (int i = 0; i < k; ++i) {
        insertAtD(head, idx + i, vals[i]);
    }
}

// удалить первый элемент, добавить элемент в конец
void popFrontD(DNode*& head) {
    if (!head) return;
    DNode* tmp = head;
    head = head->next;
    if (head) head->prev = nullptr;
    delete tmp;
}

// 6. Сортировка методом вставки по возрастанию
void insertionSortD(DNode*& head) {
    DNode* sorted = nullptr;
    DNode* cur = head;
    while (cur) {
        DNode* next = cur->next;
        cur->prev = cur->next = nullptr;
        if (!sorted || cur->data < sorted->data) {
            cur->next = sorted;
            if (sorted) sorted->prev = cur;
            sorted = cur;
        } else {
            DNode* s = sorted;
            while (s->next && s->next->data <= cur->data) s = s->next;
            cur->next = s->next;
            if (s->next) s->next->prev = cur;
            s->next = cur;
            cur->prev = s;
        }
        cur = next;
    }
    head = sorted;
}

// 7. Удаление списка
void clearDList(DNode*& head) {
    while (head) {
        DNode* tmp = head;
        head = head->next;
        delete tmp;
    }
}

int main() {
    setlocale(LC_ALL, "Russian");

    int initArr[] = {42, 15, 8, 23, 4};
    int addK[] = {99, 77};

    cout << "\n 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК \n";
    SNode* sList = createSList(initArr, 5);
    printSList(sList, "1. Исходный список");

    pushFrontS(sList, 10);
    pushBackS(sList, 50);
    insertAtS(sList, 3, 30);
    printSList(sList, "2. Добавлены 10 (начало), 50 (конец), 30 (индекс 3)");

    insertBeforeValS(sList, 23, 21);
    insertAfterValS(sList, 23, 25);
    printSList(sList, "3. Добавлены 21 (перед 23) и 25 (после 23)");

    deleteKFromS(sList, 2, 2);
    printSList(sList, "4а. Удалены 2 элемента начиная с индекса 2");
    insertKFromS(sList, 2, 2, addK);
    printSList(sList, "4б. Добавлены 2 элемента (99, 77) с индекса 2");

    popFrontS(sList);
    pushBackS(sList, 100);
    printSList(sList, "Вариант 7. Удален первый, добавлен 100 в конец");

    insertionSortS(sList);
    printSList(sList, "6. Сортировка вставками (по возрастанию)");

    clearSList(sList);
    printSList(sList, "7. После удаления списка");

    cout << "\n 2. ДВУНАПРАВЛЕННЫЙ СПИСОК \n";
    DNode* dList = createDList(initArr, 5);
    printDList(dList, "1. Исходный список");

    pushFrontD(dList, 10);
    pushBackD(dList, 50);
    insertAtD(dList, 3, 30);
    printDList(dList, "2. Добавлены 10 (начало), 50 (конец), 30 (индекс 3)");

    insertBeforeValD(dList, 23, 21);
    insertAfterValD(dList, 23, 25);
    printDList(dList, "3. Добавлены 21 (перед 23) и 25 (после 23)");

    deleteKFromD(dList, 2, 2);
    printDList(dList, "4а. Удалены 2 элемента начиная с индекса 2");
    insertKFromD(dList, 2, 2, addK);
    printDList(dList, "4б. Добавлены 2 элемента (99, 77) с индекса 2");

    popFrontD(dList);
    pushBackD(dList, 100);
    printDList(dList, "Вариант 7. Удален первый, добавлен 100 в конец");

    insertionSortD(dList);
    printDList(dList, "6. Сортировка вставками (по возрастанию)");

    clearDList(dList);
    printDList(dList, "7. После удаления списка");

    return 0;
}
