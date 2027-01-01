#pragma once

#include <stdexcept>
template <typename T>
class Queue
{
private:
    T *array;
    int front;
    int rear;
    int capacity;
    int size;

    void resize()
    {
        int newCapacity = capacity * 2;
        T *newArray = new T[newCapacity];

        for (int i = 0; i < size; ++i)
        {
            newArray[i] = array[(front + i) % capacity];
        }

        delete[] array;
        array = newArray;
        front = 0;
        rear = size - 1;
        capacity = newCapacity;
    }

public:
    Queue(int capacity = 10) : capacity(capacity), size(0), front(0), rear(-1)
    {
        array = new T[capacity];
    }

    void push(const T &value)
    {
        if (isFull())
        {
            resize();
        }

        rear = (rear + 1) % capacity;
        array[rear] = value;
        ++size;
    }

    void pop()
    {
        if (isEmpty())
        {
            throw std::out_of_range("Queue is empty");
        }
        T value = array[front];
        front = (front + 1) % capacity;
        --size;
    }
    
    bool isEmpty() const
    {
        return size == 0;
    }

    bool isFull() const
    {
        return size == capacity;
    }
};
