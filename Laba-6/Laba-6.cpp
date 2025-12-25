#include <iostream>
#include <fstream>
using namespace std;

struct Node
{
    int data;
    Node* next;
};

Node* createNode(int value)
{
    Node* p = new Node;
    p->data = value;
    p->next = nullptr;
    return p;
}

void pushBack(Node*& head, int value)
{
    if (!head)
    {
        head = createNode(value);
        return;
    }
    Node* cur = head;
    while (cur->next)
        cur = cur->next;
    cur->next = createNode(value);
}

void printList(Node* head)
{
    while (head)
    {
        cout << head->data << " ";
        head = head->next;
    }
    cout << endl;
}

Node* mergeSortedLists(Node* a, Node* b)
{
    if (!a) return b;
    if (!b) return a;

    if (a->data <= b->data)
    {
        a->next = mergeSortedLists(a->next, b);
        return a;
    }
    else
    {
        b->next = mergeSortedLists(a, b->next);
        return b;
    }
}

void swapMinMax(Node* head)
{
    if (!head) return;

    Node* minNode = head;
    Node* maxNode = head;
    Node* cur = head;

    while (cur)
    {
        if (cur->data < minNode->data)
            minNode = cur;
        if (cur->data > maxNode->data)
            maxNode = cur;
        cur = cur->next;
    }

    int t = minNode->data;
    minNode->data = maxNode->data;
    maxNode->data = t;
}

struct Stack
{
    Node* top = nullptr;
};

void push(Stack& s, int value)
{
    Node* p = createNode(value);
    p->next = s.top;
    s.top = p;
}

void pop(Stack& s)
{
    if (!s.top) return;
    Node* t = s.top;
    s.top = s.top->next;
    delete t;
}

void printStack(Stack s)
{
    Node* cur = s.top;
    while (cur)
    {
        cout << cur->data << " ";
        cur = cur->next;
    }
    cout << endl;
}

Node* insertionSort(Node* head)
{
    Node* sorted = nullptr;

    while (head)
    {
        Node* cur = head;
        head = head->next;

        if (!sorted || cur->data < sorted->data)
        {
            cur->next = sorted;
            sorted = cur;
        }
        else
        {
            Node* p = sorted;
            while (p->next && p->next->data < cur->data)
                p = p->next;
            cur->next = p->next;
            p->next = cur;
        }
    }
    return sorted;
}

int main()
{
    setlocale(LC_ALL, "rus");
    ifstream fin("input.txt");
    if (!fin)
    {
        cout << "Ошибка открытия файла\n";
        return 1;
    }

    int n, x;

    Node* A = nullptr;
    Node* B = nullptr;

    fin >> n;
    for (int i = 0; i < n; i++)
    {
        fin >> x;
        pushBack(A, x);
    }

    fin >> n;
    for (int i = 0; i < n; i++)
    {
        fin >> x;
        pushBack(B, x);
    }

    Node* merged = mergeSortedLists(A, B);
    cout << "Объединенный список: ";
    printList(merged);

    swapMinMax(merged);
    cout << "После перестановки min и max: ";
    printList(merged);

    Stack s;
    fin >> n;
    for (int i = 0; i < n; i++)
    {
        fin >> x;
        push(s, x);
        printStack(s);
    }

    pop(s);
    printStack(s);

    Node* list = nullptr;
    fin >> n;
    for (int i = 0; i < n; i++)
    {
        fin >> x;
        pushBack(list, x);
    }

    cout << "До сортировки: ";
    printList(list);
    list = insertionSort(list);
    cout << "После сортировки: ";
    printList(list);

    fin.close();
    return 0;
}
