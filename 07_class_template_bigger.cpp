#include <iostream>

// Class template compares two values of the same type.
template <class T>
class Bigger {
private:
    T first_;
    T second_;

public:
    Bigger(T first, T second) : first_(first), second_(second) {
        std::cout << "Object created.\n";
    }

    ~Bigger() {
        std::cout << "Object destroyed.\n";
    }

    T value() const {
        return first_ > second_ ? first_ : second_;
    }
};

int main() {
    int firstInt = 0;
    int secondInt = 0;
    float firstFloat = 0.0F;
    float secondFloat = 0.0F;

    std::cout << "Enter two integers: ";
    if (!(std::cin >> firstInt >> secondInt)) {
        std::cerr << "Invalid integer input.\n";
        return 1;
    }
    {
        const Bigger<int> integers(firstInt, secondInt);
        std::cout << "Bigger integer: " << integers.value() << '\n';
    }

    std::cout << "Enter two floats: ";
    if (!(std::cin >> firstFloat >> secondFloat)) {
        std::cerr << "Invalid float input.\n";
        return 1;
    }
    {
        const Bigger<float> floats(firstFloat, secondFloat);
        std::cout << "Bigger float: " << floats.value() << '\n';
    }
}
