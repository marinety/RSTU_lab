#include <iostream>
#include <cmath>
using namespace std;

double f(double x)
{
    return acos(x) - sqrt(1.0 - 0.3 * pow(x, 3));
}

double df(double x)
{
    return -1.0 / sqrt(1.0 - x * x) + (0.9 * x * x) / (2.0 * sqrt(1.0 - 0.3 * pow(x, 3)));
}

double phi(double x)
{
    double lambda = 0.8; 
    return x + lambda * f(x);
}

// 1. Метод половинного деления
double half(double a, double b, double eps)
{
    int i = 0;
    while (fabs(b - a) > eps)
    {
        double c = (a + b) / 2.0;
        i++;
        cout << i << ") a=" << a << " b=" << b << " c=" << c << " f(c)=" << f(c) << endl;
        if (f(a) * f(c) <= 0) b = c;
        else a = c;
    }
    return (a + b) / 2.0;
}

// 2. Метод Ньютона
double newton(double x, double eps)
{
    int i = 0;
    double x1 = x - f(x) / df(x);
    while (fabs(x1 - x) > eps)
    {
        i++;
        cout << i << ") x=" << x << " f(x)=" << f(x) << " x_next=" << x1 << endl;
        x = x1;
        x1 = x - f(x) / df(x);
    }
    return x1;
}

// 3. Метод итераций
double iter(double x, double eps)
{
    int i = 0;
    double x1 = phi(x);
    while (fabs(x1 - x) > eps)
    {
        i++;
        cout << i << ") x=" << x << " phi(x)=" << x1 << endl;
        x = x1;
        x1 = phi(x);
    }
    return x1;
}

int main() {
    double eps = 0.000001;
    
    cout << "Метод половинного деления:\n";
    double r1 = half(0.0, 1.0, eps); 
    cout << "Корень = " << r1 << "\n\n";

    cout << "Метод Ньютона:\n";
    double r2 = newton(0.5, eps);
    cout << "Корень = " << r2 << "\n\n";

    cout << "Метод итераций:\n";
    double r3 = iter(0.5, eps); 
    cout << "Корень = " << r3 << "\n";
    
    return 0;
}
