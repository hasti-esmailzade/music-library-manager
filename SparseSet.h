#pragma once

#include "Singer.h"

template <typename T>
class SparseSet
{
private:
    T *dense;
    int *sparse; // Maps IDs to positions in dense
    int capacity;
    int size;

public:
    SparseSet(int capacity) : capacity(capacity), size(0)
    {
        dense = new T[capacity];
        sparse = new int[capacity];
        for (int i = 0; i < capacity; i++)
        {
            sparse[i] = -1;
        }
    }

    T *getDenseArray() const
    {
        return dense;
    }

    int getSize() const
    {
        return size;
    }

    bool insert(const T &obj)
    {
        int id = obj.getId();
        if (id < 0 || id >= capacity || sparse[id] != -1)
        {
            return false;
        }
        dense[size] = obj;
        sparse[id] = size;
        size++;
        return true;
    }

    bool remove(int id)
    {
        if (id < 0 || id >= capacity || sparse[id] == -1)
        {
            return false;
        }

        int denseIndex = sparse[id];
        int lastIndex = size - 1;
        dense[denseIndex] = dense[lastIndex];
        sparse[dense[denseIndex].getId()] = denseIndex;
        sparse[id] = -1;
        size--;
        return true;
    }

    bool contains(int id)
    {
        return (id >= 0 && id < capacity && sparse[id] != -1);
    }

    T& get(int id)
    {
        if (id < 0 || id >= capacity || sparse[id] == -1)
        {
            throw runtime_error("There is no element with this id.\n");
        }
        return dense[sparse[id]];
    }

    void Display() const
    {
        for (int i = 0; i < size; i++)
        {
            dense[i].display();
        }
    }

    void clear()
    {
        delete[] dense;
        delete[] sparse;
        size = 0;
    }
};
