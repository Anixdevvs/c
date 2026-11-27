#include <cctype>
#include <cstring>
#include <iostream>
#include <stdexcept>

using namespace std;

class String {
private:
    char* data_;

public:
    explicit String(const char* text = "") : data_(nullptr) {
        if (text == nullptr) {
            throw invalid_argument("String cannot be constructed from nullptr");
        }
        const size_t size = strlen(text) + 1;
        data_ = new char[size];
        memcpy(data_, text, size);
    }

    String(const String& other) : String(other.data_) {}

    ~String() {
        delete[] data_;
    }

    String& operator=(const String& other) {
        if (this != &other) {
            String copy(other);
            swap(copy);
        }
        return *this;
    }

    String operator+(const String& other) const {
        const size_t leftSize = strlen(data_);
        const size_t rightSize = strlen(other.data_);
        String result;
        char* combined = new char[leftSize + rightSize + 1];
        memcpy(combined, data_, leftSize);
        memcpy(combined + leftSize, other.data_, rightSize + 1);
        delete[] result.data_;
        result.data_ = combined;
        return result;
    }

    bool operator<=(const String& other) const {
        return strcmp(data_, other.data_) <= 0;
    }

    size_t length() const {
        return strlen(data_);
    }

    void lower() {
        for (char* current = data_; *current != '\0'; ++current) {
            *current = static_cast<char>(
                tolower(static_cast<unsigned char>(*current)));
        }
    }

    void upper() {
        for (char* current = data_; *current != '\0'; ++current) {
            *current = static_cast<char>(
                toupper(static_cast<unsigned char>(*current)));
        }
    }

    void display() const {
        cout << data_;
    }

private:
    void swap(String& other) noexcept {
        char* temporary = data_;
        data_ = other.data_;
        other.data_ = temporary;
    }
};

int main() {
    String greeting("Hello");
    String name(" World");
    String combined = greeting + name;

    cout << "Concatenation: ";
    combined.display();
    cout << "\nLength: " << combined.length() << '\n';

    String copy;
    copy = combined;
    copy = copy;
    cout << "Assigned copy: ";
    copy.display();
    cout << "\nHello <= World: "
              << (greeting <= String("World") ? "true" : "false") << '\n';

    combined.upper();
    cout << "Uppercase: ";
    combined.display();
    combined.lower();
    cout << "\nLowercase: ";
    combined.display();
    cout << '\n';
}
