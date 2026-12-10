#include <iostream>

class Counter {
private:
    int value;

public:
    explicit Counter(int start = 0) : value(start) {}

    Counter& operator--() {
        --value;
        return *this;
    }

    Counter operator--(int) {
        Counter oldValue(*this);
        --value;
        return oldValue;
    }

    friend std::ostream& operator<<(std::ostream& out,
                                    const Counter& counter) {
        return out << counter.value;
    }
};

int main() {
    Counter count(5);
    std::cout << "Initial: " << count << '\n';
    std::cout << "Postfix result: " << count-- << '\n';
    std::cout << "After postfix: " << count << '\n';
    std::cout << "Prefix result: " << --count << '\n';
}
