#include <algorithm>
#include <iostream>

using namespace std;

class Second;

class First {
private:
    int value_;

public:
    explicit First(int value) : value_(value) {}

    friend int greatest(const First& first, const Second& second);
};

class Second {
private:
    int value_;

public:
    explicit Second(int value) : value_(value) {}

    friend int greatest(const First& first, const Second& second);
};

// Friend function accesses private members of both classes.
int greatest(const First& first, const Second& second) {
    return max(first.value_, second.value_);
}

int main() {
    const First first(42);
    const Second second(67);
    cout << "Greatest: " << greatest(first, second) << '\n';
}
