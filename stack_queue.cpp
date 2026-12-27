#include <cassert>
#include <iostream>
#include <stdexcept>
#include <vector>

template <typename T>
class Stack {
private:
    std::vector<T> data_;

public:
    void push(const T& item) { data_.push_back(item); }

    void pop() {
        if (data_.empty()) throw std::out_of_range("Stack underflow");
        data_.pop_back();
    }

    const T& top() const {
        if (data_.empty()) throw std::out_of_range("Stack is empty");
        return data_.back();
    }

    bool empty() const { return data_.empty(); }
    std::size_t size() const { return data_.size(); }
};

template <typename T>
class CircularQueue {
private:
    std::vector<T> buf_;
    std::size_t head_ = 0;
    std::size_t tail_ = 0;
    std::size_t count_ = 0;

public:
    explicit CircularQueue(std::size_t capacity) : buf_(capacity) {
        if (capacity == 0) throw std::invalid_argument("Capacity must be > 0");
    }

    bool enqueue(const T& item) {
        if (count_ == buf_.size()) return false;
        buf_[tail_] = item;
        tail_ = (tail_ + 1) % buf_.size();
        ++count_;
        return true;
    }

    T dequeue() {
        if (count_ == 0) throw std::out_of_range("Queue underflow");
        T val = buf_[head_];
        head_ = (head_ + 1) % buf_.size();
        --count_;
        return val;
    }

    bool empty() const { return count_ == 0; }
    std::size_t size() const { return count_; }
};

int main() {
    Stack<int> st;
    st.push(1);
    st.push(2);
    st.push(3);
    assert(st.top() == 3);
    st.pop();
    assert(st.top() == 2 && st.size() == 2);

    CircularQueue<int> q(3);
    assert(q.enqueue(10));
    assert(q.enqueue(20));
    assert(q.enqueue(30));
    assert(!q.enqueue(40)); // full
    assert(q.dequeue() == 10);
    assert(q.enqueue(40));  // wraps around
    assert(q.dequeue() == 20);
    assert(q.dequeue() == 30);
    assert(q.dequeue() == 40);
    assert(q.empty());

    std::cout << "stack_queue tests passed\n";
    return 0;
}
