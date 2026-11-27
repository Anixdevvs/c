#include <iostream>
#include <stdexcept>
#include <vector>

using namespace std;

class Matrix {
private:
    vector<vector<int>> values_;
    size_t rows_;
    size_t cols_;

public:
    Matrix(size_t rows, size_t cols)
        : values_(rows, vector<int>(cols, 0)), rows_(rows), cols_(cols) {
        if (rows == 0 || cols == 0) {
            throw invalid_argument("Matrix dimensions must be positive");
        }
    }

    vector<int>& operator[](size_t row) {
        return values_.at(row);
    }

    const vector<int>& operator[](size_t row) const {
        return values_.at(row);
    }

    Matrix operator*(const Matrix& other) const {
        if (cols_ != other.rows_) {
            throw invalid_argument(
                "Matrix multiplication requires left columns = right rows");
        }
        Matrix product(rows_, other.cols_);
        for (size_t row = 0; row < rows_; ++row) {
            for (size_t col = 0; col < other.cols_; ++col) {
                for (size_t k = 0; k < cols_; ++k) {
                    product[row][col] += values_[row][k] * other[k][col];
                }
            }
        }
        return product;
    }

    void display() const {
        for (const auto& row : values_) {
            for (int value : row) {
                cout << value << ' ';
            }
            cout << '\n';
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
        cout << "Product:\n";
        product.display();
    } catch (const invalid_argument& error) {
        cerr << "Cannot multiply matrices: " << error.what() << '\n';
        return 1;
    }
}
