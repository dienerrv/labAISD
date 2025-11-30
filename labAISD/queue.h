#ifndef UNTITLED1_QUEUE_H
#define UNTITLED1_QUEUE_H
#include "Tree.h"
struct List {
    List* next = nullptr;
    List* prev = nullptr;
    Node* data;
};

class Queue {
    List* top;
    List* back;
    unsigned length;
public:
    Queue();
    bool isEmpty();
    void add(Node* value);
    Node* push();
};

#endif //UNTITLED1_QUEUE_H#pragma once
