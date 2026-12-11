#pragma once
#include <iostream>
#include <algorithm>
#include <stdexcept>

const int MAX_STACK_SIZE = 100000000;

template <typename T>
class TStack
{
private:
    size_t memSize;
    int topInd;
    T* pMem;

public:
    TStack(size_t size = 1) : memSize(size)
    {
        if (memSize == 0 || memSize > MAX_STACK_SIZE)
            throw std::out_of_range("Invalid stack size");
        topInd = -1;
        pMem = new T[memSize]();
    }

    TStack(const TStack<T>& st) : memSize(st.memSize), topInd(st.topInd)
    {
        T* newMem = new T[memSize]();
        try
        {
            std::copy(st.pMem, st.pMem + memSize, newMem);
        }
        catch (...)
        {
            delete[] newMem;
            throw;
        }
        pMem = newMem;
    }

    TStack(TStack<T>&& st) noexcept : memSize(st.memSize), topInd(st.topInd), pMem(st.pMem)
    {
        st.memSize = 0;
        st.topInd = -1;
        st.pMem = nullptr;
    }

    ~TStack()
    {
        delete[] pMem;
    }

    TStack<T>& operator=(const TStack<T>& st)
    {
        if (this == &st)
            return *this;

        T* newMem = new T[st.memSize]();
        try
        {
            std::copy(st.pMem, st.pMem + st.memSize, newMem);
        }
        catch (...)
        {
            delete[] newMem;
            throw;
        }

        delete[] pMem;
        memSize = st.memSize;
        topInd = st.topInd;
        pMem = newMem;

        return *this;
    }

    bool operator==(const TStack<T>& st) const
    {
        if (memSize != st.memSize || size() != st.size())
            return false;
        for (size_t i = 0; i < size(); i++)
        {
            if (pMem[i] != st.pMem[i])
                return false;
        }
        return true;
    }

    bool operator!=(const TStack<T>& st) const
    {
        return !(*this == st);
    }

    size_t size() const { return static_cast<size_t>(topInd + 1); }
    bool isEmpty() const { return topInd == -1; }
    bool isFull() const { return topInd == static_cast<int>(memSize) - 1; }

    T Top() const
    {
        if (isEmpty())
            throw std::out_of_range("Stack is empty");
        return pMem[topInd];
    }

    void push(const T& elem)
    {
        if (isFull())
            throw std::out_of_range("Stack overflow");
        pMem[++topInd] = elem;
    }

    void pop()
    {
        if (isEmpty())
            throw std::out_of_range("Stack underflow");
        topInd--;
    }
};