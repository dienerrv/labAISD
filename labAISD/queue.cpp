#include "queue.h"

Queue::Queue() {
    top = nullptr;
    back = nullptr;
    length = 0;
}

bool Queue::isEmpty() {
    if (length > 0) return false;
    else return true;
}

void Queue::add(Node* value) {
    List* curr = new List;
    if (length == 0) {
        back = top = curr;
    }
    else {
        curr->next = back;
        back->prev = curr;
        back = curr;
    }
    back->data = value;
    length++;
}

Node* Queue::push() {
    List* del = top;
    Node* value = top->data;
    if (length == 1) {
        top = back = nullptr;
    }
    else {
        top = top->prev;
        top->next = nullptr;
    } delete del;
    length--;
    return value;
}