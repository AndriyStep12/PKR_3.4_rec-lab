#include "pch.h"
#include "CppUnitTest.h"

using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace Lab3_4 {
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
}

namespace UnitTest_Lab3_4
{
    TEST_CLASS(UnitTest_Lab3_4)
    {
    public:

        TEST_METHOD(IsSublist_PositiveTest)
        {
            using namespace Lab3_4;
            Node* L1 = nullptr;
            Node* L2 = nullptr;

            int valuesL2[] = { 1, 2, 3, 4, 5, 6, 7 };
            for (int val : valuesL2) {
                appendNode(L2, L2, val);
            }

            int valuesL1[] = { 4, 5, 6 };
            for (int val : valuesL1) {
                appendNode(L1, L1, val);
            }

            bool result = isSublist(L1, L2, L2, false);
            Assert::IsTrue(result);

            deleteList(L1);
            deleteList(L2);
        }

        TEST_METHOD(IsSublist_NegativeTest)
        {
            using namespace Lab3_4;
            Node* L1 = nullptr;
            Node* L2 = nullptr;

            int valuesL2[] = { 1, 2, 3, 4, 5, 6, 7 };
            for (int val : valuesL2) {
                appendNode(L2, L2, val);
            }

            int valuesL1[] = { 3, 5, 6 };
            for (int val : valuesL1) {
                appendNode(L1, L1, val);
            }

            bool result = isSublist(L1, L2, L2, false);
            Assert::IsFalse(result);

            deleteList(L1);
            deleteList(L2);
        }
    };
}