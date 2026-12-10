#include <iostream>

class Temperature {
private:
    double celsius;

public:
    explicit Temperature(double value) : celsius(value) {}

    friend bool operator==(const Temperature& left,
                           const Temperature& right) {
        return left.celsius == right.celsius;
    }

    friend bool operator<(const Temperature& left,
                          const Temperature& right) {
        return left.celsius < right.celsius;
    }
};

int main() {
    Temperature morning(18.5), evening(22.0);
    std::cout << std::boolalpha;
    std::cout << "Same temperature? " << (morning == evening) << '\n';
    std::cout << "Morning is cooler? " << (morning < evening) << '\n';
}
