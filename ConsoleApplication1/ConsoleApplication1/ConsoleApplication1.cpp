#include <iostream>
#include <iomanip>
#include <cstdlib>
#include <ctime>

template <typename T>
class Matrix {
private:
    int rows, cols;
    T** data;

    void allocateMemory() {
        data = new T * [rows];
        for (int i = 0; i < rows; i++) {
            data[i] = new T[cols];
        }
    }

    void freeMemory() {
        if (data) {
            for (int i = 0; i < rows; i++) {
                delete[] data[i];
            }
            delete[] data;
            data = nullptr;
        }
    }

public:
    
    Matrix(int r, int c) : rows(r), cols(c) {
        allocateMemory();
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = 0;
    }

    
    Matrix(const Matrix& other) : rows(other.rows), cols(other.cols) {
        allocateMemory();
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = other.data[i][j];
    }

    Matrix& operator=(const Matrix& other) {
        if (this != &other) {
            freeMemory();
            rows = other.rows;
            cols = other.cols;
            allocateMemory();
            for (int i = 0; i < rows; i++)
                for (int j = 0; j < cols; j++)
                    data[i][j] = other.data[i][j];
        }
        return *this;
    }

   
    ~Matrix() {
        freeMemory();
    }

   
    void input() {
        std::cout << "Введіть елементи матриці (" << rows << "x" << cols << "):\n";
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                std::cin >> data[i][j];
    }

   
    void randomFill(T minVal = 0, T maxVal = 10) {
        srand(time(0));
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                data[i][j] = minVal + rand() % (maxVal - minVal + 1);
    }

    
    void print() const {
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < cols; j++)
                std::cout << std::setw(5) << data[i][j];
            std::cout << "\n";
        }
    }

    T minElement() const {
        T minVal = data[0][0];
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                if (data[i][j] < minVal)
                    minVal = data[i][j];
        return minVal;
    }

    
    T maxElement() const {
        T maxVal = data[0][0];
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                if (data[i][j] > maxVal)
                    maxVal = data[i][j];
        return maxVal;
    }

   
    Matrix operator+(const Matrix& other) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] + other.data[i][j];
        return result;
    }

    Matrix operator-(const Matrix& other) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] - other.data[i][j];
        return result;
    }

    Matrix operator*(const Matrix& other) const {
        if (cols != other.rows) {
            throw std::runtime_error("Неможливо перемножити матриці: невідповідні розміри!");
        }
        Matrix result(rows, other.cols);
        for (int i = 0; i < rows; i++) {
            for (int j = 0; j < other.cols; j++) {
                result.data[i][j] = 0;
                for (int k = 0; k < cols; k++)
                    result.data[i][j] += data[i][k] * other.data[k][j];
            }
        }
        return result;
    }

    Matrix operator/(T scalar) const {
        Matrix result(rows, cols);
        for (int i = 0; i < rows; i++)
            for (int j = 0; j < cols; j++)
                result.data[i][j] = data[i][j] / scalar;
        return result;
    }
};


int main() {
    Matrix<int> A(3, 3);
    A.randomFill(1, 9);
    std::cout << "Матриця A:\n";
    A.print();

    Matrix<int> B(3, 3);
    B.randomFill(1, 9);
    std::cout << "\nМатриця B:\n";
    B.print();

    std::cout << "\nA + B:\n";
    (A + B).print();

    std::cout << "\nA - B:\n";
    (A - B).print();

    std::cout << "\nA / 2:\n";
    (A / 2).print();

    std::cout << "\nМакс(A) = " << A.maxElement() << ", Мін(A) = " << A.minElement() << "\n";

    return 0;
}

