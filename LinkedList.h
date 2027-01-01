#pragma once

#include <iostream>
#include <stdexcept>

using namespace std;

template <typename T>
class Node
{
public:
    T data;
    Node *next;
    Node(T value) : data(value), next(nullptr) {}
};

template <typename T>
class LinkedList
{
private:
    Node<T> *head;

public:
    LinkedList() : head(nullptr) {}

    ~LinkedList()
    {
        Node<T> *current = head;
        while (current)
        {
            Node<T> *temp = current;
            current = current->next;
            delete temp;
        }
    }

    Node<T> *getHead()
    {
        return head;
    }

    void addFront(T value)
    {
        {
            Node<T> *newNode = new Node<T>(value);
            newNode->next = head;
            head = newNode;
        }
    }

    void addBack(T value)
    {
        Node<T> *newNode = new Node<T>(value);
        if (!head)
        {
            head = newNode;
        }
        else
        {
            Node<T> *current = head;
            while (current->next)
            {
                current = current->next;
            }
            current->next = newNode;
        }
    }

    void remove(int id)
    {
        if (!head)
            return;

        if (head->data.getId() == id)
        {
            Node<T> *temp = head;
            head = head->next;
            delete temp;
            return;
        }

        Node<T> *current = head;
        while (current->next && current->next->data.getId() != id)
        {
            current = current->next;
        }

        if (current->next)
        {
            Node<T> *temp = current->next;
            current->next = current->next->next;
            delete temp;
        }
    }

    void Display() const
    {
        Node<T> *current = head;
        while (current)
        {
            current->data.display();
            cout << "\n";
            current = current->next;
        }
    }

    T search(int id) const
    {
        Node<T> *current = head;
        while (current)
        {
            if (current->data.getId() == id)
            {
                return current->data;
            }
            current = current->next;
        }
        throw runtime_error("There is no element with this id.");
    }

    void clear()
    {
        Node<T> *current = head;
        while (current != nullptr)
        {
            Node<T> *temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
    }
};
