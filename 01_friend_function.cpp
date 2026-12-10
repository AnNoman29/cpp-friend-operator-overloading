#include <iostream>

class Rectangle {
private:
    double width;
    double height;

public:
    Rectangle(double w, double h) : width(w), height(h) {}
    friend double area(const Rectangle& rectangle);
};

double area(const Rectangle& rectangle) {
    return rectangle.width * rectangle.height;
}

int main() {
    Rectangle room(5.0, 3.0);
    std::cout << "Area: " << area(room) << '\n';
}
