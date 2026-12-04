#include <cmath>
#include <iomanip>
#include <iostream>
class Function { public: virtual double operator()(double x) const = 0; virtual ~Function() {} };
class MyFunction : public Function { public: double operator()(double x) const override { return std::log(1+x)/(1+x*x); } };
class Integration { public: virtual double operator()(double a,double b,double eps) const = 0; virtual ~Integration() {} };
class Trapz : public Integration {
    const Function& f;
public:
    explicit Trapz(const Function& fun):f(fun) {}
    double operator()(double a,double b,double eps) const override {
        int n=1; double h=b-a, old=h*(f(a)+f(b))/2;
        for (;;) {
            double sum=0; for (int k=0;k<n;++k) sum+=f(a+(k+0.5)*h);
            double next=(old+h*sum)/2;
            if (std::fabs(next-old)<eps) return next;
            old=next; n*=2; h/=2;
        }
    }
};
int main() { MyFunction f; Trapz t(f); std::cout << "TRAPZ Int: " << std::setprecision(7) << t(0,2,1e-7) << '\n'; }
