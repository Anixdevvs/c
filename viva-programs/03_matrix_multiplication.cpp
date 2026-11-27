#include <iostream>
#include <stdexcept>
#include <vector>

class Matrix {
private:
    std::vector<std::vector<int>> values_;
    std::size_t rows_;
    std::size_t cols_;

public:
    Matrix(std::size_t rows, std::size_t cols)
        : values_(rows, std::vector<int>(cols, 0)), rows_(rows), cols_(cols) {
        if (rows == 0 || cols == 0) {
            throw std::invalid_argument("Matrix dimensions must be positive");
        }
    }

    std::vector<int>& operator[](std::size_t row) {
        return values_.at(row);
    }

    const std::vector<int>& operator[](std::size_t row) const {
        return values_.at(row);
    }

    Matrix operator*(const Matrix& other) const {
        if (cols_ != other.rows_) {
            throw std::invalid_argument(
                "Matrix multiplication requires left columns = right rows");
        }
        Matrix product(rows_, other.cols_);
        for (std::size_t row = 0; row < rows_; ++row) {
            for (std::size_t col = 0; col < other.cols_; ++col) {
                for (std::size_t k = 0; k < cols_; ++k) {
                    product[row][col] += values_[row][k] * other[k][col];
                }
            }
        }
        return product;
    }

    void display() const {
        for (const auto& row : values_) {
            for (int value : row) {
                std::cout << value << ' ';
            }
            std::cout << '\n';
        }
    }
};

int main() {
    Matrix first(2, 3);
    Matrix second(3, 2);

    first[0] = {1, 2, 3};
    first[1] = {4, 5, 6};
    second[0] = {7, 8};
    second[1] = {9, 10};
    second[2] = {11, 12};

    try {
        const Matrix product = first * second;
        std::cout << "Product:\n";
        product.display();
    } catch (const std::invalid_argument& error) {
        std::cerr << "Cannot multiply matrices: " << error.what() << '\n';
        return 1;
    }
}
