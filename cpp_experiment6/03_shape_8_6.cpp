#include <iostream>
class Shape { public: virtual double getArea() const=0; virtual double getPerim() const=0; virtual ~Shape() {} };
class Rectangle : public Shape {
    double width,height;
public: Rectangle(double w,double h):width(w),height(h) {}
    double getArea() const override { return width*height; }
    double getPerim() const override { return 2*(width+height); }
};
class Circle : public Shape {
    double radius;
public: explicit Circle(double r):radius(r) {}
    double getArea() const override { return 3.141592653589793*radius*radius; }
    double getPerim() const override { return 2*3.141592653589793*radius; }
};
int main() { Rectangle r(4,5); Circle c(2); Shape* shapes[]={&r,&c};
    for (Shape* s:shapes) std::cout << "area=" << s->getArea() << ", perimeter=" << s->getPerim() << '\n'; }
