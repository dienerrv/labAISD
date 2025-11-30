#include "array.h"
#include <stdexcept>

Array::Array() {
    size = 0;
    data = new int[size];
}
Array::Array(const Array& other) {
    size = other.size;
    if (size > 0) {
        data = new int[size];
        for (unsigned i = 0; i < size; ++i)
            data[i] = other.data[i];
    }
    else {
        data = nullptr;
    }
}

int Array::getSize() {
    return size;
}

void Array::pop() {
    int* a = new int[size - 1];
    for (int i = 0; i < size - 1;i++) {
        a[i] = data[i + 1];
    }
    data = a;
    size--;
}

void Array::addElement(unsigned index, int value) {
    if (index > size) {
        throw std::out_of_range("Index out of range");
    }
    int* arr = new int[size + 1];

    for (unsigned i = 0; i < index; i++) {
        arr[i] = data[i];
    }
    arr[index] = value;

    for (unsigned i = index; i < size; i++) {
        arr[i + 1] = data[i];
    }
    delete[] data;
    data = arr;
    ++size;
}

void Array::push(int value) {
    this->addElement(0, value);

}

void Array::pushBack(int value) {
    this->addElement(size, value);
}

int& Array::operator[](unsigned index) {
    if (index >= size)
        throw std::out_of_range("Index out of range!");
    return data[index];
}

Array& Array::operator=(const Array& other) {
    if (this == &other)
        return *this;

    delete[] data;
    size = other.size;
    if (size > 0) {
        data = new int[size];
        for (unsigned i = 0; i < size; ++i)
            data[i] = other.data[i];
    }
    else {
        data = nullptr;
    }
    return *this;
}

Array::~Array() {
    delete[] data;
}