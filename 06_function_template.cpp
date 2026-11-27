#include <iostream>

using namespace std;

// Function template works with multiple arithmetic types.
template <class T>
T square(T n) {
    return n * n;
}

int main() {
    cout << "int: " << square(5) << '\n';
    cout << "float: " << square(1.5F) << '\n';
    cout << "double: " << square(2.5) << '\n';
    cout << "long: " << square(12L) << '\n';
}
