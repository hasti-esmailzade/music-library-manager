#pragma once

#include <iostream>
#include <stdexcept>

template <typename T>
class Vector
{
private:
    T *arr;
    size_t capacity;
    size_t size;
    void resize(size_t new_capacity)
    {
        T *new_arr = new T[new_capacity];
        for (size_t i = 0; i < size; ++i)
        {
            new_arr[i] = arr[i];
        }
        delete[] arr;
        arr = new_arr;
        capacity = new_capacity;
    }

public:
    Vector() : arr(nullptr), capacity(0), size(0) {}

    size_t getSize() const
    {
        return size;
    }

    size_t getCapacity() const
    {
        return capacity;
    }

    bool isEmpty() const
    {
        return size == 0;
    }

    void pushBack(const T &value)
    {
        if (size == capacity)
        {
            size_t new_capacity = capacity == 0 ? 1 : capacity * 2;
            resize(new_capacity);
        }
        arr[size++] = value;
    }

    void popBack()
    {
        if (isEmpty())
        {
            throw std::out_of_range("Vector is empty!");
        }
        --size;
    }

    T &operator[](size_t index)
    {
        if (index >= size)
        {
            throw std::out_of_range("Index out of range!");
        }
        return arr[index];
    }

    const T &operator[](size_t index) const
    {
        if (index >= size)
        {
            throw std::out_of_range("Index out of range!");
        }
        return arr[index];
    }

    void clear()
    {
        delete[] arr;
        arr = nullptr;
        size = 0;
        capacity = 0;
    }

    void insert(size_t index, const T &value)
    {
        if (index > size)
            return;

        if (size == capacity)
        {
            resize(capacity == 0 ? 1 : capacity * 2);
        }
        for (size_t i = size; i > index; --i)
        {
            arr[i] = arr[i - 1];
        }
        arr[index] = value;
        ++size;
    }

    int binarySearch(int id) const
    {
        int left = 0, right = size - 1;
        while (left <= right)
        {
            int mid = left + (right - left) / 2;
            if (arr[mid].getId() == id)
            {
                return mid; // Found
            }
            else if (arr[mid].getId() < id)
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
        return -1; // Not found
    }

    void sortedInsert(const T &value)
    {
        int left = 0, right = size - 1;
        int pos = 0;

        while (left <= right)
        {
            int mid = left + (right - left) / 2;
            if (arr[mid].getId() < value.getId())
            {
                left = mid + 1;
            }
            else
            {
                right = mid - 1;
            }
        }
        pos = left;

        insert(pos, value);
    }

    void erase(size_t index)
    {
        if (index >= size)
            return;

        for (size_t i = index; i < size - 1; ++i)
        {
            arr[i] = arr[i + 1];
        }
        --size;
    }
};
