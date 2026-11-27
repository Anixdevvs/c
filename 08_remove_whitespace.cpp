#include <fstream>
#include <iostream>

using namespace std;

bool isWhitespace(char character) {
    return character == ' ' || character == '\t' || character == '\v' ||
           character == '\n' || character == '\r' || character == '\f';
}

int main() {
    ifstream input("input.txt", ios::binary);
    if (!input) {
        cerr << "Could not open input.txt for reading.\n";
        return 1;
    }

    ofstream output("output.txt", ios::binary);
    if (!output) {
        cerr << "Could not open output.txt for writing.\n";
        return 1;
    }

    char character = '\0';
    while (input.get(character)) {
        if (!isWhitespace(character)) {
            output.put(character);
        }
    }

    if (!input.eof()) {
        cerr << "An error occurred while reading input.txt.\n";
        return 1;
    }
    if (!output) {
        cerr << "An error occurred while writing output.txt.\n";
        return 1;
    }

    cout << "Whitespace removed. Output written to output.txt.\n";
}
