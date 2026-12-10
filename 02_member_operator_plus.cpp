#include <iostream>

class Distance {
private:
    int meters;

public:
    explicit Distance(int m = 0) : meters(m) {}

    Distance operator+(const Distance& other) const {
        return Distance(meters + other.meters);
    }

    void display() const {
        std::cout << meters << " meters\n";
    }
};

int main() {
    Distance d1(12), d2(8);
    Distance total = d1 + d2;
    std::cout << "Total distance: ";
    total.display();
}
