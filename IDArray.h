#pragma once

class IDArray {
private:
    int* data;
    int count;
    int capacity;

    void resize();

public:
    IDArray();
    ~IDArray();

    void add(int id);
    void remove(int id);
    bool contains(int id) const;

    int getCount() const { return count; }
    int get(int index) const { return data[index]; }
    const int* getAll() const { return data; }
};

