#ifndef MYPRORITYQUEUE_H
#define MYPRORITYQUEUE_H

#include <list>

template <typename T, typename Comp>
class MyPriorityQueue
{
private:
    std::list<T> _data;
    Comp _comp;

public:
    // insert item in o(n) time comlexity
    void push(const T& val);
    // poll item in o(1) time complexity
    void poll();
    // remove the worst (lowest-priority) item in O(1)
    void pollWorst();
    // return first item in queue
    const T& top() const;
    // check if queue is empty
    bool empty() const;
    // return number of items in queue
    size_t size() const;
};

template <typename T, typename Comp>
void MyPriorityQueue<T, Comp>::push(const T& val)
{
    // tempate iterator
    typename std::list<T>::iterator it;

    // run all over queue from begin to end
    for (it = _data.begin(); it != _data.end(); ++it)
    {
        // use comperator functor that we create
        // need to come before the current item that iterator point on
        if (_comp(val, *it))
        {
            break;  // find the spot-break out of loop
        }
    }

    // insert the item infront of val spot
    _data.insert(it, val);
}

template <typename T, typename Comp>
void MyPriorityQueue<T, Comp>::poll()
{
    if (_data.empty())
    {
        return;  // queue is empty there is no what to poll
    }
    // poll first item on top of queue O(1)
    _data.pop_front();
}

template <typename T, typename Comp>
const T& MyPriorityQueue<T, Comp>::top() const
{
    return _data.front();  // return reference to first elemnt of the queue
}

template <typename T, typename Comp>
bool MyPriorityQueue<T, Comp>::empty() const
{
    return _data.empty();  // use empty method to check if queue is empty
}

template <typename T, typename Comp>
void MyPriorityQueue<T, Comp>::pollWorst()
{
    if (_data.empty()) return;
    _data.pop_back();  // worst item is always at the back (list is sorted best-first)
}

template <typename T, typename Comp>
size_t MyPriorityQueue<T, Comp>::size() const
{
    return _data.size();
}
#endif