#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

class List {
public:
    virtual ~List() = default;
    virtual void store(int value) = 0;
    virtual int retrieve() = 0;
};

class Stack : public List {
private:
    vector<int> values_;
    size_t capacity_;

public:
    explicit Stack(size_t capacity) : capacity_(capacity) {}

    void store(int value) override {
        if (values_.size() == capacity_) {
            throw overflow_error("Stack is full");
        }
        values_.push_back(value);
    }

    int retrieve() override {
        if (values_.empty()) {
            throw underflow_error("Stack is empty");
        }
        const int value = values_.back();
        values_.pop_back();
        return value;
    }
};

class Queue : public List {
private:
    vector<int> values_;
    size_t capacity_;
    size_t front_ = 0;
    size_t size_ = 0;

public:
    explicit Queue(size_t capacity)
        : values_(capacity), capacity_(capacity) {}

    void store(int value) override {
        if (size_ == capacity_) {
            throw overflow_error("Queue is full");
        }
        const size_t back = (front_ + size_) % capacity_;
        values_[back] = value;
        ++size_;
    }

    int retrieve() override {
        if (size_ == 0) {
            throw underflow_error("Queue is empty");
        }
        const int value = values_[front_];
        front_ = (front_ + 1) % capacity_;
        --size_;
        return value;
    }
};

int main() {
    Stack stack(2);
    try {
        stack.store(10);
        stack.store(20);
        stack.store(30);
    } catch (const overflow_error& error) {
        cout << "Stack overflow handled: " << error.what() << '\n';
    }
    cout << "Stack (LIFO): " << stack.retrieve() << '\n';
    cout << "Stack (LIFO): " << stack.retrieve() << '\n';
    try {
        stack.retrieve();
    } catch (const underflow_error& error) {
        cout << "Stack underflow handled: " << error.what() << '\n';
    }

    Queue queue(2);
    try {
        queue.store(10);
        queue.store(20);
        queue.store(30);
    } catch (const overflow_error& error) {
        cout << "Queue overflow handled: " << error.what() << '\n';
    }
    cout << "Queue (FIFO): " << queue.retrieve() << '\n';
    cout << "Queue (FIFO): " << queue.retrieve() << '\n';
    try {
        queue.retrieve();
    } catch (const underflow_error& error) {
        cout << "Queue underflow handled: " << error.what() << '\n';
    }
}
