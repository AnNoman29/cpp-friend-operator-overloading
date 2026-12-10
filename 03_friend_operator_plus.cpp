#include <iostream>

class Distance {
private:
    int meters;

public:
    explicit Distance(int m = 0) : meters(m) {}

    friend Distance operator+(const Distance& left,
                              const Distance& right);

    void display() const {
        std::cout << meters << " meters\n";
    }
};

Distance operator+(const Distance& left, const Distance& right) {
    return Distance(left.meters + right.meters);
}

int main() {
    Distance d1(12), d2(8);
    Distance total = d1 + d2;
    std::cout << "Total distance: ";
    total.display();
}
