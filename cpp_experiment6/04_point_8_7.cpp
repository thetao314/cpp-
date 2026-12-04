#include <iostream>
class Point {
    int x,y;
public:
    Point(int a,int b):x(a),y(b) {}
    Point& operator++() { ++x; ++y; return *this; }
    Point operator++(int) { Point old=*this; ++*this; return old; }
    Point& operator--() { --x; --y; return *this; }
    Point operator--(int) { Point old=*this; --*this; return old; }
    void show() const { std::cout << '(' << x << ',' << y << ")\n"; }
};
int main() { Point p(2,3); std::cout << "initial: "; p.show();
    std::cout << "prefix ++: "; (++p).show(); std::cout << "postfix ++ returns: "; (p++).show();
    std::cout << "prefix --: "; (--p).show(); std::cout << "postfix -- returns: "; (p--).show();
    std::cout << "final: "; p.show(); }
