#ifndef _QUEUE
#define _QUEUE

#define QUEUE_SIZE 20

class Queue
{
private:
    char items[QUEUE_SIZE];
    int front;
    int back;
public:
    /**
     * Default constructor
     */
    Queue();
    /**
     * Check if the queue is empty
     */
    bool isEmpty();
    /**
     * Check if the queue is full
     */
    bool isFull();
    /**
     * pop item from the front of the queue
     */
    bool dequeue();
    /**
     * peek the first item at queue
     */
    char peek();
    /**
     * push item to the back of the queue
     */
    bool enqueue(char item);

};
#endif