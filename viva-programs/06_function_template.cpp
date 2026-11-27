#include <iostream>

// Function template works with multiple arithmetic types.
template <class T>
T square(T n) {
    return n * n;
}

int main() {
    std::cout << "int: " << square(5) << '\n';
    std::cout << "float: " << square(1.5F) << '\n';
    std::cout << "double: " << square(2.5) << '\n';
    std::cout << "long: " << square(12L) << '\n';
}
