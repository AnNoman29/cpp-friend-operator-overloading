#include <iostream>

class Point {
private:
    int x;
    int y;

public:
    Point(int xValue = 0, int yValue = 0) : x(xValue), y(yValue) {}

    friend std::ostream& operator<<(std::ostream& out, const Point& point);
    friend std::istream& operator>>(std::istream& in, Point& point);
};

std::ostream& operator<<(std::ostream& out, const Point& point) {
    out << '(' << point.x << ", " << point.y << ')';
    return out;
}

std::istream& operator>>(std::istream& in, Point& point) {
    in >> point.x >> point.y;
    return in;
}

int main() {
    Point p;
    std::cout << "Enter x and y: ";
    if (std::cin >> p) {
        std::cout << "Point = " << p << '\n';
    } else {
        std::cerr << "Invalid input.\n";
        return 1;
    }
}
