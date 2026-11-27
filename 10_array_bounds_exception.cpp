#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

class Array {
private:
    std::vector<int> values_;

public:
    explicit Array(std::size_t size) : values_(size) {}

    int& operator[](std::size_t index) {
        if (index >= values_.size()) {
            throw std::out_of_range("Array index is outside the valid range");
        }
        return values_[index];
    }

    std::size_t size() const {
        return values_.size();
    }
};

int main() {
    Array values(3);
    for (std::size_t index = 0; index < values.size(); ++index) {
        values[index] = static_cast<int>((index + 1) * 10);
    }

    std::cout << "Element at index 1: " << values[1] << '\n';
    try {
        std::cout << values[5] << '\n';
    } catch (const std::out_of_range& error) {
        std::cout << "Caught exception: " << error.what() << '\n';
    }
    std::cout << "Program continues after the catch.\n";
}
