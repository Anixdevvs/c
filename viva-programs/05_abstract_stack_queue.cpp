#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class List {
public:
    virtual ~List() = default;
    virtual void store(int value) = 0;
    virtual int retrieve() = 0;
};

class Stack : public List {
private:
    std::vector<int> values_;
    std::size_t capacity_;

public:
    explicit Stack(std::size_t capacity) : capacity_(capacity) {}

    void store(int value) override {
        if (values_.size() == capacity_) {
            throw std::overflow_error("Stack is full");
        }
        values_.push_back(value);
    }

    int retrieve() override {
        if (values_.empty()) {
            throw std::underflow_error("Stack is empty");
        }
        const int value = values_.back();
        values_.pop_back();
        return value;
    }
};

class Queue : public List {
private:
    std::vector<int> values_;
    std::size_t capacity_;
    std::size_t front_ = 0;
    std::size_t size_ = 0;

public:
    explicit Queue(std::size_t capacity)
        : values_(capacity), capacity_(capacity) {}

    void store(int value) override {
        if (size_ == capacity_) {
            throw std::overflow_error("Queue is full");
        }
        const std::size_t back = (front_ + size_) % capacity_;
        values_[back] = value;
        ++size_;
    }

    int retrieve() override {
        if (size_ == 0) {
            throw std::underflow_error("Queue is empty");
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
    } catch (const std::overflow_error& error) {
        std::cout << "Stack overflow handled: " << error.what() << '\n';
    }
    std::cout << "Stack (LIFO): " << stack.retrieve() << '\n';
    std::cout << "Stack (LIFO): " << stack.retrieve() << '\n';
    try {
        stack.retrieve();
    } catch (const std::underflow_error& error) {
        std::cout << "Stack underflow handled: " << error.what() << '\n';
    }

    Queue queue(2);
    try {
        queue.store(10);
        queue.store(20);
        queue.store(30);
    } catch (const std::overflow_error& error) {
        std::cout << "Queue overflow handled: " << error.what() << '\n';
    }
    std::cout << "Queue (FIFO): " << queue.retrieve() << '\n';
    std::cout << "Queue (FIFO): " << queue.retrieve() << '\n';
    try {
        queue.retrieve();
    } catch (const std::underflow_error& error) {
        std::cout << "Queue underflow handled: " << error.what() << '\n';
    }
}
