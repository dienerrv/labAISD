#ifndef UNTITLED1_DYNAMICARRAY_H
#define UNTITLED1_DYNAMICARRAY_H


class Array {
private:
    int size;
    int* data;
public:
    Array();
    Array(const Array& other);
    int getSize();
    void pop();
    void addElement(unsigned index, int value);
    void push(int value);
    void pushBack(int value);
    int& operator[](unsigned index);
    Array& operator=(const Array& other);
    ~Array();
};

#endif //UNTITLED1_DYNAMICARRAY_H