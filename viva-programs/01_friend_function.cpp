#include <iostream>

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
    return first.value_ > second.value_ ? first.value_ : second.value_;
}

int main() {
    const First first(42);
    const Second second(67);
    std::cout << "Greatest: " << greatest(first, second) << '\n';
}
