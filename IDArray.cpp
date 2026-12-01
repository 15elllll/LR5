//динамический массив
#include "IDArray.h"

IDArray::IDArray() : data(nullptr), count(0), capacity(0) {}

IDArray::~IDArray() {
    delete[] data;
}

void IDArray::resize() {
    int newCapacity = (capacity == 0) ? 4 : capacity * 2;
    int* newData = new int[newCapacity];

    for (int i = 0; i < count; ++i) {
        newData[i] = data[i];
    }

    delete[] data;
    data = newData;
    capacity = newCapacity;
}

void IDArray::add(int id) {
    if (contains(id)) return;

    if (count >= capacity) {
        resize();
    }
    data[count++] = id;
}

void IDArray::remove(int id) {
    for (int i = 0; i < count; ++i) {
        if (data[i] == id) {
            for (int j = i; j < count - 1; ++j) {
                data[j] = data[j + 1];
            }
            count--;
            return;
        }
    }
}

bool IDArray::contains(int id) const {
    for (int i = 0; i < count; ++i) {
        if (data[i] == id) {
            return true;
        }
    }
    return false;
}

