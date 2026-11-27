#include <cstddef>
#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

class Array {
private:
    vector<int> values_;

public:
    explicit Array(size_t size) : values_(size) {}

    int& operator[](size_t index) {
        if (index >= values_.size()) {
            throw out_of_range("Array index is outside the valid range");
        }
        return values_[index];
    }

    const int& operator[](size_t index) const {
        if (index >= values_.size()) {
            throw out_of_range("Array index is outside the valid range");
        }
        return values_[index];
    }

    size_t size() const {
        return values_.size();
    }
};

int main() {
    Array values(3);
    for (size_t index = 0; index < values.size(); ++index) {
        values[index] = static_cast<int>((index + 1) * 10);
    }

    cout << "Element at index 1: " << values[1] << '\n';
    try {
        cout << values[5] << '\n';
    } catch (const out_of_range& error) {
        cout << "Caught exception: " << error.what() << '\n';
    }
    cout << "Program continues after the catch.\n";
}
