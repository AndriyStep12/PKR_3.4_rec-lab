#include <iostream>

struct Node {
    int data;
    Node* next;
};

void appendNode(Node*& head, Node* current, int value) {
    if (!head) {
        head = new Node{ value, nullptr };
        head->next = head;
        return;
    }
    if (current->next == head) {
        current->next = new Node{ value, head };
        return;
    }
    appendNode(head, current->next, value);
}

void printList(Node* head, Node* current) {
    if (!head) return;
    std::cout << current->data << " ";
    if (current->next == head) {
        std::cout << std::endl;
        return;
    }
    printList(head, current->next);
}

bool checkMatch(Node* l1_curr, Node* l2_curr, Node* l1_head) {
    if (l1_curr->data != l2_curr->data) {
        return false;
    }
    if (l1_curr->next == l1_head) {
        return true;
    }
    return checkMatch(l1_curr->next, l2_curr->next, l1_head);
}

bool isSublist(Node* l1_head, Node* l2_head, Node* l2_curr, bool hasStarted) {
    if (!l1_head) return true;
    if (!l2_head) return false;

    if (hasStarted && l2_curr == l2_head) {
        return false;
    }

    if (checkMatch(l1_head, l2_curr, l1_head)) {
        return true;
    }

    return isSublist(l1_head, l2_head, l2_curr->next, true);
}

void freeNodes(Node* current, Node* head) {
    if (current->next != head) {
        freeNodes(current->next, head);
    }
    delete current;
}

void deleteList(Node*& head) {
    if (!head) return;
    freeNodes(head, head);
    head = nullptr;
}

int main() {
    Node* L1 = nullptr;
    Node* L2 = nullptr;

    std::cout << "Step 1: Creating circular singly linked list L2..." << std::endl;
    int valuesL2[] = { 1, 2, 3, 4, 5, 6, 7 };
    for (int val : valuesL2) {
        appendNode(L2, L2, val);
    }
    std::cout << "List L2: ";
    printList(L2, L2);

    std::cout << "\nStep 2: Creating circular singly linked list L1..." << std::endl;
    int valuesL1[] = { 4, 5, 6 };
    for (int val : valuesL1) {
        appendNode(L1, L1, val);
    }
    std::cout << "List L1: ";
    printList(L1, L1);

    std::cout << "\nStep 3: Checking if L1 is a sublist of L2..." << std::endl;
    bool result = isSublist(L1, L2, L2, false);

    if (result) {
        std::cout << "Result: L1 IS a sublist of L2." << std::endl;
    }
    else {
        std::cout << "Result: L1 IS NOT a sublist of L2." << std::endl;
    }

    std::cout << "\nStep 4: Creating another circular list L3 to test a failing case..." << std::endl;
    Node* L3 = nullptr;
    int valuesL3[] = { 3, 5, 6 };
    for (int val : valuesL3) {
        appendNode(L3, L3, val);
    }
    std::cout << "List L3: ";
    printList(L3, L3);

    bool result2 = isSublist(L3, L2, L2, false);
    if (result2) {
        std::cout << "Result: L3 IS a sublist of L2." << std::endl;
    }
    else {
        std::cout << "Result: L3 IS NOT a sublist of L2." << std::endl;
    }

    std::cout << "\nStep 5: Freeing allocated memory..." << std::endl;
    deleteList(L1);
    deleteList(L2);
    deleteList(L3);
    std::cout << "Memory cleared. Program finished." << std::endl;


    return 0;
}