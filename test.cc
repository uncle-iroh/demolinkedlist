#include <iostream>

class Node {
public:
    int data;
    Node* next;
    Node(int val) : data(val), next(nullptr) {}
};

class LinkedList {
private:
    Node* head;

    Node* insertHelper(Node* node, int val) {
        if (!node) return new Node(val);
        node->next = insertHelper(node->next, val);
        return node;
    }

    bool searchHelper(Node* node, int val) const {
        if (!node) return false;
        if (node->data == val) return true;
        return searchHelper(node->next, val);
    }

    int lengthHelper(Node* node) const {
        if (!node) return 0;
        return 1 + lengthHelper(node->next);
    }

    void deleteHelper(Node* node) {
        if (!node) return;
        deleteHelper(node->next);
        delete node;
    }

public:
    LinkedList() : head(nullptr) {}
    ~LinkedList() { deleteHelper(head); }

    void insert(int val)       { head = insertHelper(head, val); }
    bool search(int val) const { return searchHelper(head, val); }
    int  length() const        { return lengthHelper(head); }
};

int main() {
    LinkedList list;

    list.insert(10);
    list.insert(20);
    list.insert(30);

    std::cout << "Length:    " << list.length() << "\n";
    std::cout << "Search 20: " << (list.search(20) ? "found" : "not found") << "\n";
    std::cout << "Search 99: " << (list.search(99) ? "found" : "not found") << "\n";

    return 0;
}
