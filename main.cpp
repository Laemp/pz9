#include <iostream>
#include <cmath>
#include <exception>
#include <type_traits>

using namespace std;

template <typename T>
class Array {
private:
    T* data;
    int size;

public:
    Array(int size) : size(size) {
        data = new T[size];
        for (int i = 0; i < size; i++)
            data[i] = T();
    }

    ~Array() {
        delete[] data;
    }

    void set(int index, T value) {
        if (!is_arithmetic<T>::value)
            throw bad_typeid();

        if (index < 0 || index >= size)
            throw out_of_range("Index out of range");

        data[index] = value;
    }

    T get(int index) const {
        if (index < 0 || index >= size)
            throw out_of_range("Index out of range");

        return data[index];
    }

    double distance(const Array<T>& other) const {
        if (!is_arithmetic<T>::value)
            throw bad_typeid();

        if (size != other.size)
            throw invalid_argument("Array sizes must be equal");

        double sum = 0.0;
        for (int i = 0; i < size; i++) {
            double diff = static_cast<double>(data[i] - other.data[i]);
            sum += diff * diff;
        }

        return sqrt(sum);
    }

    friend ostream& operator<<(ostream& os, const Array<T>& arr) {
        os << "[ ";
        for (int i = 0; i < arr.size; i++)
            os << arr.data[i] << " ";
        os << "]";
        return os;
    }
};

int main() {
    try {
        Array<int> a(3), b(3);

        a.set(0, 1);
        a.set(1, 2);
        a.set(2, 3);

        b.set(0, 4);
        b.set(1, 5);
        b.set(2, 6);

        cout << "A = " << a << endl;
        cout << "B = " << b << endl;

        cout << "Distance = " << a.distance(b) << endl;
    }
    catch (exception& e) {
        cout << "Exception: " << e.what() << endl;
    }
}