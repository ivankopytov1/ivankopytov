#include <iostream>
#include <locale.h>

using namespace std;

// Узел для однонаправленного списка, стека и очереди
struct SNode {
    int data;
    SNode* next;
};

// Узел для двунаправленного списка
struct DNode {
    int data;
    DNode* prev;
    DNode* next;
};

// 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК

SNode* createSList(const int* arr, int n) {
    SNode *head = nullptr, *tail = nullptr;
    for (int i = 0; i < n; ++i) {
        SNode* node = new SNode{arr[i], nullptr};
        if (!head) head = tail = node;
        else { tail->next = node; tail = node; }
    }
    return head;
}

void printSList(SNode* head, const char* title) {
    cout << title << ": ";
    if (!head) { cout << "Пуст\n"; return; }
    for (SNode* cur = head; cur; cur = cur->next) cout << cur->data << " ";
    cout << "\n";
}

void pushFrontS(SNode*& head, int val) { head = new SNode{val, head}; }

void pushBackS(SNode*& head, int val) {
    SNode* node = new SNode{val, nullptr};
    if (!head) { head = node; return; }
    SNode* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = node;
}

void insertAtS(SNode*& head, int idx, int val) {
    if (idx <= 0 || !head) { pushFrontS(head, val); return; }
    SNode* cur = head;
    for (int i = 0; i < idx - 1 && cur->next; ++i) cur = cur->next;
    cur->next = new SNode{val, cur->next};
}

void insertBeforeValS(SNode*& head, int target, int val) {
    if (!head) return;
    if (head->data == target) { pushFrontS(head, val); return; }
    SNode* cur = head;
    while (cur->next && cur->next->data != target) cur = cur->next;
    if (cur->next) cur->next = new SNode{val, cur->next};
}

void insertAfterValS(SNode* head, int target, int val) {
    SNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (cur) cur->next = new SNode{val, cur->next};
}

void deleteKFromS(SNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    if (idx <= 0) {
        while (head && k-- > 0) { SNode* t = head; head = head->next; delete t; }
        return;
    }
    SNode* prev = head;
    for (int i = 0; i < idx - 1 && prev->next; ++i) prev = prev->next;
    while (prev->next && k-- > 0) {
        SNode* t = prev->next;
        prev->next = t->next;
        delete t;
    }
}

void insertKFromS(SNode*& head, int idx, int k, const int* vals) {
    for (int i = 0; i < k; ++i) insertAtS(head, idx + i, vals[i]);
}

void popFrontS(SNode*& head) {
    if (!head) return;
    SNode* t = head; head = head->next; delete t;
}

void insertionSortS(SNode*& head) {
    SNode* sorted = nullptr;
    while (head) {
        SNode* cur = head;
        head = head->next;
        if (!sorted || cur->data < sorted->data) {
            cur->next = sorted; sorted = cur;
        } else {
            SNode* s = sorted;
            while (s->next && s->next->data <= cur->data) s = s->next;
            cur->next = s->next; s->next = cur;
        }
    }
    head = sorted;
}

void clearSList(SNode*& head) {
    while (head) { SNode* t = head; head = head->next; delete t; }
}

// 2. ДВУНАПРАВЛЕННЫЙ СПИСОК

DNode* createDList(const int* arr, int n) {
    DNode *head = nullptr, *tail = nullptr;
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
    if (!head) { cout << "Пуст\n"; return; }
    for (DNode* cur = head; cur; cur = cur->next) cout << cur->data << " ";
    cout << "\n";
}

void pushFrontD(DNode*& head, int val) {
    DNode* node = new DNode{val, nullptr, head};
    if (head) head->prev = node;
    head = node;
}

void pushBackD(DNode*& head, int val) {
    if (!head) { pushFrontD(head, val); return; }
    DNode* cur = head;
    while (cur->next) cur = cur->next;
    cur->next = new DNode{val, cur, nullptr};
}

void insertAtD(DNode*& head, int idx, int val) {
    if (idx <= 0 || !head) { pushFrontD(head, val); return; }
    DNode* cur = head;
    for (int i = 0; i < idx - 1 && cur->next; ++i) cur = cur->next;
    DNode* node = new DNode{val, cur, cur->next};
    if (cur->next) cur->next->prev = node;
    cur->next = node;
}

void insertBeforeValD(DNode*& head, int target, int val) {
    DNode* cur = head;
    while (cur && cur->data != target) cur = cur->next;
    if (!cur) return;
    if (!cur->prev) { pushFrontD(head, val); return; }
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

void deleteKFromD(DNode*& head, int idx, int k) {
    if (!head || k <= 0) return;
    DNode* cur = head;
    for (int i = 0; i < idx && cur; ++i) cur = cur->next;
    while (cur && k-- > 0) {
        DNode* nxt = cur->next;
        if (cur->prev) cur->prev->next = cur->next;
        else head = cur->next;
        if (cur->next) cur->next->prev = cur->prev;
        delete cur;
        cur = nxt;
    }
}

void insertKFromD(DNode*& head, int idx, int k, const int* vals) {
    for (int i = 0; i < k; ++i) insertAtD(head, idx + i, vals[i]);
}

void popFrontD(DNode*& head) {
    if (!head) return;
    DNode* t = head; head = head->next;
    if (head) head->prev = nullptr;
    delete t;
}

void insertionSortD(DNode*& head) {
    DNode* sorted = nullptr;
    while (head) {
        DNode* cur = head;
        head = head->next;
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
            s->next = cur; cur->prev = s;
        }
    }
    head = sorted;
}

void clearDList(DNode*& head) {
    while (head) { DNode* t = head; head = head->next; delete t; }
}

// 3. СТЕК 

struct Stack {
    SNode* top = nullptr;
};

void pushStack(Stack& st, int val) { st.top = new SNode{val, st.top}; }

int popStack(Stack& st) {
    SNode* t = st.top;
    int val = t->data;
    st.top = st.top->next;
    delete t;
    return val;
}

bool isEmptyStack(const Stack& st) { return st.top == nullptr; }

// Печать стека от вершины (индекс 0) к основанию
void printStack(Stack& st, const char* title) {
    cout << title << ": ";
    if (isEmptyStack(st)) { cout << "Пуст\n"; return; }
    Stack tmp;
    while (!isEmptyStack(st)) {
        int v = popStack(st);
        cout << v << " ";
        pushStack(tmp, v);
    }
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
    cout << "\n";
}

// Вставка в начало (на вершину стека)
void pushFrontStack(Stack& st, int val) { pushStack(st, val); }

// Вставка в конец (на дно стека)
void pushBackStack(Stack& st, int val) {
    Stack tmp;
    while (!isEmptyStack(st)) pushStack(tmp, popStack(st));
    pushStack(st, val);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}

// Вставка по индексу от вершины
void insertAtStack(Stack& st, int idx, int val) {
    Stack tmp;
    for (int i = 0; i < idx && !isEmptyStack(st); ++i) pushStack(tmp, popStack(st));
    pushStack(st, val);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}

// Вставка перед заданным значением
void insertBeforeStack(Stack& st, int target, int val) {
    Stack tmp;
    while (!isEmptyStack(st) && st.top->data != target) pushStack(tmp, popStack(st));
    if (!isEmptyStack(st)) pushStack(st, val);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}

// Вставка после заданного значения
void insertAfterStack(Stack& st, int target, int val) {
    Stack tmp;
    while (!isEmptyStack(st) && st.top->data != target) pushStack(tmp, popStack(st));
    if (!isEmptyStack(st)) {
        pushStack(tmp, popStack(st));
        pushStack(st, val);
    }
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}

// Удалить k элементов начиная с индекса
void deleteKFromStack(Stack& st, int idx, int k) {
    Stack tmp;
    for (int i = 0; i < idx && !isEmptyStack(st); ++i) pushStack(tmp, popStack(st));
    while (!isEmptyStack(st) && k-- > 0) popStack(st);
    while (!isEmptyStack(tmp)) pushStack(st, popStack(tmp));
}

// Добавить k элементов начиная с индекса
void insertKFromStack(Stack& st, int idx, int k, const int* vals) {
    for (int i = 0; i < k; ++i) insertAtStack(st, idx + i, vals[i]);
}

// Сортировка стека методом вставки по возрастанию
void insertionSortStack(Stack& st) {
    Stack sorted;
    while (!isEmptyStack(st)) {
        int cur = popStack(st);
        while (!isEmptyStack(sorted) && sorted.top->data < cur) {
            pushStack(st, popStack(sorted));
        }
        pushStack(sorted, cur);
    }
    while (!isEmptyStack(sorted)) pushStack(st, popStack(sorted));
}

void clearStack(Stack& st) {
    while (!isEmptyStack(st)) popStack(st);
}

// 4. ОЧЕРЕДЬ 

struct Queue {
    SNode* head = nullptr;
    SNode* tail = nullptr;
    int size = 0;
};

void enqueue(Queue& q, int val) {
    SNode* node = new SNode{val, nullptr};
    if (!q.tail) q.head = q.tail = node;
    else { q.tail->next = node; q.tail = node; }
    q.size++;
}

int dequeue(Queue& q) {
    SNode* t = q.head;
    int val = t->data;
    q.head = q.head->next;
    if (!q.head) q.tail = nullptr;
    delete t;
    q.size--;
    return val;
}

void printQueue(Queue& q, const char* title) {
    cout << title << ": ";
    if (q.size == 0) { cout << "Пуста\n"; return; }
    int n = q.size;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        cout << v << " ";
        enqueue(q, v);
    }
    cout << "\n";
}

// Вставка в начало очереди
void pushFrontQueue(Queue& q, int val) {
    int n = q.size;
    enqueue(q, val);
    for (int i = 0; i < n; ++i) enqueue(q, dequeue(q));
}

// Вставка в конец очереди
void pushBackQueue(Queue& q, int val) { enqueue(q, val); }

// Вставка по индексу
void insertAtQueue(Queue& q, int idx, int val) {
    int n = q.size;
    if (idx < 0) idx = 0;
    if (idx > n) idx = n;
    for (int i = 0; i < idx; ++i) enqueue(q, dequeue(q));
    enqueue(q, val);
    for (int i = idx; i < n; ++i) enqueue(q, dequeue(q));
}

// Вставка перед заданным значением
void insertBeforeQueue(Queue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        if (!inserted && v == target) {
            enqueue(q, val);
            inserted = true;
        }
        enqueue(q, v);
    }
}

// Вставка после заданного значения
void insertAfterQueue(Queue& q, int target, int val) {
    int n = q.size;
    bool inserted = false;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        enqueue(q, v);
        if (!inserted && v == target) {
            enqueue(q, val);
            inserted = true;
        }
    }
}

// Удалить k элементов начиная с индекса
void deleteKFromQueue(Queue& q, int idx, int k) {
    int n = q.size;
    for (int i = 0; i < n; ++i) {
        int v = dequeue(q);
        if (i < idx || i >= idx + k) enqueue(q, v);
    }
}

// Добавить k элементов начиная с индекса
void insertKFromQueue(Queue& q, int idx, int k, const int* vals) {
    for (int i = 0; i < k; ++i) insertAtQueue(q, idx + i, vals[i]);
}

// Сортировка очереди методом вставки по возрастанию
void insertionSortQueue(Queue& q) {
    int n = q.size;
    if (n <= 1) return;
    int* arr = new int[n];
    for (int i = 0; i < n; ++i) arr[i] = dequeue(q);
    for (int i = 1; i < n; ++i) {
        int key = arr[i], j = i - 1;
        while (j >= 0 && arr[j] > key) { arr[j + 1] = arr[j]; --j; }
        arr[j + 1] = key;
    }
    for (int i = 0; i < n; ++i) enqueue(q, arr[i]);
    delete[] arr;
}

void clearQueue(Queue& q) {
    while (q.size > 0) dequeue(q);
}

int main() {
    setlocale(LC_ALL, "Russian");

    int initArr[] = {42, 15, 8, 23, 4};
    int addK[] = {99, 77};

    //  1. ОДНОНАПРАВЛЕННЫЙ СПИСОК 
    cout << "\n 1. ОДНОНАПРАВЛЕННЫЙ СПИСОК \n";
    SNode* sList = createSList(initArr, 5);
    printSList(sList, "1.1. Исходный");
    pushFrontS(sList, 10); pushBackS(sList, 50); insertAtS(sList, 3, 30);
    printSList(sList, "1.2. Добавлены 10 (нач), 50 (кон), 30 (инд 3)");
    insertBeforeValS(sList, 23, 21); insertAfterValS(sList, 23, 25);
    printSList(sList, "1.3. Добавлены 21 (до 23) и 25 (после 23)");
    deleteKFromS(sList, 2, 2);
    printSList(sList, "1.4а. Удалены 2 элемента с индекса 2");
    insertKFromS(sList, 2, 2, addK);
    printSList(sList, "1.4б. Добавлены 2 элемента (99, 77) с индекса 2");
    popFrontS(sList); pushBackS(sList, 100);
    printSList(sList, "Удален первый, добавлен 100 в конец");
    insertionSortS(sList);
    printSList(sList, "1.6. Сортировка вставками");
    clearSList(sList);
    printSList(sList, "1.7. После удаления");

    //  2. ДВУНАПРАВЛЕННЫЙ СПИСОК 
    cout << "\n 2. ДВУНАПРАВЛЕННЫЙ СПИСОК \n";
    DNode* dList = createDList(initArr, 5);
    printDList(dList, "2.1. Исходный");
    pushFrontD(dList, 10); pushBackD(dList, 50); insertAtD(dList, 3, 30);
    printDList(dList, "2.2. Добавлены 10 (нач), 50 (кон), 30 (инд 3)");
    insertBeforeValD(dList, 23, 21); insertAfterValD(dList, 23, 25);
    printDList(dList, "2.3. Добавлены 21 (до 23) и 25 (после 23)");
    deleteKFromD(dList, 2, 2);
    printDList(dList, "2.4а. Удалены 2 элемента с индекса 2");
    insertKFromD(dList, 2, 2, addK);
    printDList(dList, "2.4б. Добавлены 2 элемента (99, 77) с индекса 2");
    popFrontD(dList); pushBackD(dList, 100);
    printDList(dList, "Удален первый, добавлен 100 в конец");
    insertionSortD(dList);
    printDList(dList, "2.6. Сортировка вставками");
    clearDList(dList);
    printDList(dList, "2.7. После удаления");

    // 3. СТЕК (LIFO) 
    cout << "\n 3. СТЕК (LIFO) \n";
    Stack st;
    for (int i = 4; i >= 0; --i) pushStack(st, initArr[i]);
    printStack(st, "3.1. Исходный стек (от вершины)");
    pushFrontStack(st, 10); pushBackStack(st, 50); insertAtStack(st, 3, 30);
    printStack(st, "3.2. Добавлены 10 (нач), 50 (кон), 30 (инд 3)");
    insertBeforeStack(st, 23, 21); insertAfterStack(st, 23, 25);
    printStack(st, "3.3. Добавлены 21 (до 23) и 25 (после 23)");
    deleteKFromStack(st, 2, 2);
    printStack(st, "3.4а. Удалены 2 элемента с индекса 2");
    insertKFromStack(st, 2, 2, addK);
    printStack(st, "3.4б. Добавлены 2 элемента (99, 77) с индекса 2");
    popStack(st); pushBackStack(st, 100);
    printStack(st, "Удален первый, добавлен 100 в конец");
    insertionSortStack(st);
    printStack(st, "3.6. Сортировка вставками");
    clearStack(st);
    printStack(st, "3.7. После удаления");

    //  4. ОЧЕРЕДЬ (FIFO) 
    cout << "\n 4. ОЧЕРЕДЬ (FIFO)\n";
    Queue q;
    for (int i = 0; i < 5; ++i) enqueue(q, initArr[i]);
    printQueue(q, "4.1. Исходная очередь (от начала)");
    pushFrontQueue(q, 10); pushBackQueue(q, 50); insertAtQueue(q, 3, 30);
    printQueue(q, "4.2. Добавлены 10 (нач), 50 (кон), 30 (инд 3)");
    insertBeforeQueue(q, 23, 21); insertAfterQueue(q, 23, 25);
    printQueue(q, "4.3. Добавлены 21 (до 23) и 25 (после 23)");
    deleteKFromQueue(q, 2, 2);
    printQueue(q, "4.4а. Удалены 2 элемента с индекса 2");
    insertKFromQueue(q, 2, 2, addK);
    printQueue(q, "4.4б. Добавлены 2 элемента (99, 77) с индекса 2");
    dequeue(q); pushBackQueue(q, 100);
    printQueue(q, " Удален первый, добавлен 100 в конец");
    insertionSortQueue(q);
    printQueue(q, "4.6. Сортировка вставками");
    clearQueue(q);
    printQueue(q, "4.7. После удаления");

    return 0;
}
