#include <cctype>
#include <cstring>
#include <iostream>
#include <stdexcept>

class String {
private:
    char* data_;

public:
    explicit String(const char* text = "") : data_(nullptr) {
        if (text == nullptr) {
            throw std::invalid_argument("String cannot be constructed from nullptr");
        }
        const std::size_t size = std::strlen(text) + 1;
        data_ = new char[size];
        std::memcpy(data_, text, size);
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
        const std::size_t leftSize = std::strlen(data_);
        const std::size_t rightSize = std::strlen(other.data_);
        String result;
        char* combined = new char[leftSize + rightSize + 1];
        std::memcpy(combined, data_, leftSize);
        std::memcpy(combined + leftSize, other.data_, rightSize + 1);
        delete[] result.data_;
        result.data_ = combined;
        return result;
    }

    bool operator<=(const String& other) const {
        return std::strcmp(data_, other.data_) <= 0;
    }

    std::size_t length() const {
        return std::strlen(data_);
    }

    void lower() {
        for (char* current = data_; *current != '\0'; ++current) {
            *current = static_cast<char>(
                std::tolower(static_cast<unsigned char>(*current)));
        }
    }

    void upper() {
        for (char* current = data_; *current != '\0'; ++current) {
            *current = static_cast<char>(
                std::toupper(static_cast<unsigned char>(*current)));
        }
    }

    void display() const {
        std::cout << data_;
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

    std::cout << "Concatenation: ";
    combined.display();
    std::cout << "\nLength: " << combined.length() << '\n';

    String copy;
    copy = combined;
    copy = copy;
    std::cout << "Assigned copy: ";
    copy.display();
    std::cout << "\nHello <= World: "
              << (greeting <= String("World") ? "true" : "false") << '\n';

    combined.upper();
    std::cout << "Uppercase: ";
    combined.display();
    combined.lower();
    std::cout << "\nLowercase: ";
    combined.display();
    std::cout << '\n';
}
