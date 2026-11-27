#include <algorithm>
#include <iostream>

using namespace std;

class Second {
private:
    int value_;

public:
    explicit Second(int value) : value_(value) {}

    int getValue() const {
        return value_;
    }
};

class First {
private:
    int value_;

public:
    explicit First(int value) : value_(value) {}

    int greatest(const Second& second) const {
        return max(value_, second.getValue());
    }
};

int main() {
    const First first(35);
    const Second second(28);
    cout << "Greatest: " << first.greatest(second) << '\n';
}
