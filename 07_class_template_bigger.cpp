#include <algorithm>
#include <iostream>

using namespace std;

// Class template compares two values of the same type.
template <class T>
class Bigger {
private:
    T first_;
    T second_;

public:
    Bigger(T first, T second) : first_(first), second_(second) {
        cout << "Object created.\n";
    }

    ~Bigger() {
        cout << "Object destroyed.\n";
    }

    T value() const {
        return max(first_, second_);
    }
};

int main() {
    int firstInt = 0;
    int secondInt = 0;
    float firstFloat = 0.0F;
    float secondFloat = 0.0F;

    cout << "Enter two integers: ";
    if (!(cin >> firstInt >> secondInt)) {
        cerr << "Invalid integer input.\n";
        return 1;
    }
    {
        const Bigger<int> integers(firstInt, secondInt);
        cout << "Bigger integer: " << integers.value() << '\n';
    }

    cout << "Enter two floats: ";
    if (!(cin >> firstFloat >> secondFloat)) {
        cerr << "Invalid float input.\n";
        return 1;
    }
    {
        const Bigger<float> floats(firstFloat, secondFloat);
        cout << "Bigger float: " << floats.value() << '\n';
    }
}
