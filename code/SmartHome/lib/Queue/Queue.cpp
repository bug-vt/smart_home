#include "Queue.hpp"

Queue::Queue() : front(0), back(0)
{
}

bool Queue::isEmpty()
{
    return front == back;
}

bool Queue::isFull()
{
    return (back+1)%QUEUE_SIZE == front;
}

bool Queue::dequeue()
{
    bool valid = false;
    if(!isEmpty())
    {
        front = (front + 1) % QUEUE_SIZE;
        valid = true;
    }
    return valid;
}

char Queue::peek()
{
    if(!isEmpty())
    {
        return items[front+1];
    }
    else
    {
        return 0;
    }
}

bool Queue::enqueue(char item)
{
    bool valid = false;
    if(!isFull())
    {
        back = (back+1)%QUEUE_SIZE;
        items[back] = item;
        valid = true;
    }
    return valid;    
}