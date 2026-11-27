#include <fstream>
#include <iostream>

bool isWhitespace(char character) {
    return character == ' ' || character == '\t' || character == '\v' ||
           character == '\n' || character == '\r' || character == '\f';
}

int main() {
    std::ifstream input("input.txt", std::ios::binary);
    if (!input) {
        std::cerr << "Could not open input.txt for reading.\n";
        return 1;
    }

    std::ofstream output("output.txt", std::ios::binary);
    if (!output) {
        std::cerr << "Could not open output.txt for writing.\n";
        return 1;
    }

    char character = '\0';
    while (input.get(character)) {
        if (!isWhitespace(character)) {
            output.put(character);
        }
    }

    if (!input.eof()) {
        std::cerr << "An error occurred while reading input.txt.\n";
        return 1;
    }
    if (!output) {
        std::cerr << "An error occurred while writing output.txt.\n";
        return 1;
    }

    std::cout << "Whitespace removed. Output written to output.txt.\n";
}
