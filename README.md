# C++ Friend Functions & Operator Overloading

A practical, beginner-friendly guide to **friend functions**, **operator overloading**, and how they work together in C++.

> Language standard: C++17  
> Level: Beginner → Intermediate  
> Build system: CMake or a direct `g++` command

## Contents

- [1. Learning objectives](#1-learning-objectives)
- [2. What is a friend function?](#2-what-is-a-friend-function)
- [3. What is operator overloading?](#3-what-is-operator-overloading)
- [4. Friend functions and operators together](#4-friend-functions-and-operators-together)
- [5. Complete examples](#5-complete-examples)
- [6. Build and run](#6-build-and-run)
- [7. Important rules and limitations](#7-important-rules-and-limitations)
- [8. Member vs friend operator](#8-member-vs-friend-operator)
- [9. Practice tasks](#9-practice-tasks)
- [10. References](#10-references)

## 1. Learning objectives

After studying this repository, you should be able to:

1. Explain why a class may declare a function as `friend`.
2. Distinguish a friend function from a member function.
3. Overload arithmetic, comparison, stream, and unary operators.
4. Choose between a member operator and a non-member operator.
5. Write readable operator overloads without changing an operator's expected meaning.

## 2. What is a friend function?

A **friend function** is an ordinary non-member function that is granted access to a class's private and protected members.

A friend is declared inside the class with the keyword `friend`, but it is **not a member** of that class. It is usually defined outside the class.

### Basic syntax

```cpp
class Box {
private:
    int length;

public:
    explicit Box(int value) : length(value) {}

    friend void showLength(const Box& box);
};

void showLength(const Box& box) {
    // Allowed because showLength is a friend of Box.
    std::cout << box.length << '\n';
}
```

### Concept figure

```mermaid
flowchart TD
    A["Box class"] --> B["private: length"]
    A --> C["friend declaration"]
    C --> D["showLength(const Box&)"]
    D --> E["May access box.length"]
    F["Ordinary non-friend function"] --> G["Cannot access box.length"]
```

### Important points

- A friend function is called like a normal function: `showLength(box)`.
- It has no implicit `this` pointer.
- It is not called with the member-access operator (`box.showLength()`).
- Friendship is explicit and must be granted by the class.
- Friendship is not automatically inherited, mutual, or transitive.
- Use friendship sparingly: it creates a close relationship between the function and the class.

## 3. What is operator overloading?

**Operator overloading** gives an existing C++ operator a suitable meaning for a user-defined type.

For example, if `Complex` represents a complex number, overloading `+` lets us write:

```cpp
Complex result = first + second;
```

instead of calling a function such as:

```cpp
Complex result = first.add(second);
```

### General syntax

Member function:

```cpp
class Type {
public:
    Type operator+(const Type& other) const;
};
```

Non-member function:

```cpp
class Type {
public:
    friend Type operator+(const Type& left, const Type& right);
};
```

### How the expression is interpreted

For a member overload:

```cpp
a + b
```

is conceptually treated as:

```cpp
a.operator+(b)
```

For a non-member overload, it is conceptually treated as:

```cpp
operator+(a, b)
```

The compiler chooses a valid overload using the normal overload-resolution rules.

## 4. Friend functions and operators together

A friend operator is useful when an operator should be a **non-member function** but still needs access to private data.

A classic example is `operator<<`:

```cpp
std::cout << object;
```

The left operand is an `std::ostream`, not an object of your class. Therefore, a member `operator<<` of your class would not fit the expression. A non-member overload is the natural design.

### Stream insertion diagram

```mermaid
flowchart LR
    A["std::cout"] --> C["operator<<(ostream&, const Student&)"]
    B["student object"] --> C
    C --> D["Returns ostream&"]
    D --> E["Supports chaining: cout << s1 << s2"]
```

Example declaration:

```cpp
friend std::ostream& operator<<(std::ostream& out, const Student& student);
```

The function is non-member, can access `Student`'s private fields, and returns the stream by reference so output operations can be chained.

## 5. Complete examples

Each example is a separate program in `examples/`.

### Example 1 — Basic friend function

File: [`examples/01_friend_function.cpp`](examples/01_friend_function.cpp)

```cpp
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
```

Expected output:

```text
Area: 15
```

### Example 2 — Overloading `+` as a member function

File: [`examples/02_member_operator_plus.cpp`](examples/02_member_operator_plus.cpp)

```cpp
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
    Distance d1(12);
    Distance d2(8);
    Distance total = d1 + d2;

    std::cout << "Total distance: ";
    total.display();
}
```

Expected output:

```text
Total distance: 20 meters
```

### Example 3 — Overloading `+` as a friend function

File: [`examples/03_friend_operator_plus.cpp`](examples/03_friend_operator_plus.cpp)

```cpp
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
    Distance d1(12);
    Distance d2(8);
    Distance total = d1 + d2;

    std::cout << "Total distance: ";
    total.display();
}
```

Expected output:

```text
Total distance: 20 meters
```

Notice that the friend version has two explicit operands. It is a non-member function, even though it can read the private `meters` field.

### Example 4 — Overloading `<<` and `>>`

File: [`examples/04_stream_operators.cpp`](examples/04_stream_operators.cpp)

```cpp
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
```

Example run:

```text
Enter x and y: 4 9
Point = (4, 9)
```

Why are these friend functions?

- The left operand of `<<` is the stream (`std::cout`).
- The left operand of `>>` is the input stream (`std::cin`).
- Both operators need access to the `Point` object's private coordinates.
- Returning the stream by reference supports chaining and preserves normal stream behavior.

### Example 5 — Comparison operator

File: [`examples/05_comparison_operator.cpp`](examples/05_comparison_operator.cpp)

```cpp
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
    Temperature morning(18.5);
    Temperature evening(22.0);

    std::cout << std::boolalpha;
    std::cout << "Same temperature? " << (morning == evening) << '\n';
    std::cout << "Morning is cooler? " << (morning < evening) << '\n';
}
```

Expected output:

```text
Same temperature? false
Morning is cooler? true
```

For real-world floating-point measurements, direct equality may be inappropriate because of rounding. Consider an application-specific tolerance when comparing approximate values.

### Example 6 — Unary operator overload

File: [`examples/06_unary_operator.cpp`](examples/06_unary_operator.cpp)

```cpp
#include <iostream>

class Counter {
private:
    int value;

public:
    explicit Counter(int start = 0) : value(start) {}

    // Prefix decrement: --counter
    Counter& operator--() {
        --value;
        return *this;
    }

    // Postfix decrement: counter--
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
```

Expected output:

```text
Initial: 5
Postfix result: 5
After postfix: 4
Prefix result: 3
```

The unused `int` parameter distinguishes postfix from prefix decrement. It is a language convention, not a value supplied by the programmer.

## 6. Build and run

### Option A — Compile one example with g++

From the repository root:

```bash
g++ -std=c++17 -Wall -Wextra -pedantic examples/01_friend_function.cpp -o friend_demo
./friend_demo
```

Replace the source filename to run another example.

### Option B — Build all examples with CMake

```bash
cmake -S . -B build
cmake --build build
```

Run an executable from the `build` directory. For example:

```bash
./build/friend_function
```

On Windows, the executable may have an `.exe` extension.

## 7. Important rules and limitations

1. **You cannot create new operators.** You can only overload existing operators.
2. **You cannot change precedence, associativity, or the number of operands** of an operator.
3. At least one operand must be a user-defined type (or a type involving one) for an overloaded operator.
4. Operators such as `::`, `.`, `.*`, `?:`, and `sizeof` cannot be overloaded.
5. Some operators must be overloaded as member functions, including `operator=`, `operator[]`, `operator()`, and `operator->`.
6. Overloading should preserve the operator's familiar meaning. For example, `+` should normally combine values rather than print a message or mutate an unrelated object.
7. Prefer `const` references for read-only class operands to avoid unnecessary copies.
8. A friend declaration grants access; it does not make the function a class member.

## 8. Member vs friend operator

| Feature | Member operator | Friend/non-member operator |
|---|---|---|
| Declared as | Class member | Non-member; may be declared `friend` |
| Left operand | The class object for binary member operators | Explicit parameter |
| Access to private data | Direct | Only if friendship is granted (or public interface is used) |
| `stream << object` | Not suitable as a member of `object`'s class | Natural non-member overload |
| Symmetric conversions | Can be less flexible when the left operand must convert | Often more flexible because either operand can participate in conversions |

**Rule of thumb:** use a member operator when the left operand naturally is the current object and the operator modifies or acts on that object. Use a non-member operator when symmetry matters or when the left operand is another type, as with stream insertion.

## 9. Practice tasks

Try these without looking at a solution first:

1. Create a `Complex` class and overload `+` using a friend function.
2. Add `-` and `*` operators to the `Complex` class.
3. Overload `!=` for a `Student` class.
4. Create a `Time` class and overload `<<` to print `hours:minutes`.
5. Overload prefix and postfix `++` for a `Counter`.
6. Explain why `operator<<` is generally a non-member function.

## 10. References

Use these authoritative references for further reading:

- [cppreference — Friend declaration](https://en.cppreference.com/w/cpp/language/friend)
- [cppreference — Operator overloading](https://en.cppreference.com/w/cpp/language/operators)
- [cppreference — Operator precedence](https://en.cppreference.com/w/cpp/language/operator_precedence)
- [C++ Core Guidelines](https://isocpp.github.io/CppCoreGuidelines/CppCoreGuidelines) — general guidance on interfaces, operators, and class design
- [LearnCpp — Overloading operators using member functions](https://www.learncpp.com/cpp-tutorial/overloading-operators-using-member-functions/)
- [LearnCpp — Overloading operators using friend functions](https://www.learncpp.com/cpp-tutorial/overloading-operators-using-friend-functions/)

---

## Repository structure

```text
cpp-friend-operator-overloading/
├── README.md
├── CMakeLists.txt
├── .gitignore
└── examples/
    ├── 01_friend_function.cpp
    ├── 02_member_operator_plus.cpp
    ├── 03_friend_operator_plus.cpp
    ├── 04_stream_operators.cpp
    ├── 05_comparison_operator.cpp
    └── 06_unary_operator.cpp
```

## License

This educational repository is released under the MIT License. See [LICENSE](LICENSE).
