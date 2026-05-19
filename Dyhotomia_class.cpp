#include "Dyhotomia_class.h"
#include <cmath>
#include <iostream>
#include <iomanip>

// Варіант 3: f(x) = x - 1 / (3 - sin(3.6 * x))
static double func(double x)
{
    double denom = 3.0 - sin(3.6 * x);
    if (fabs(denom) < 1e-12)
        return 1e+12;
    return x - 1.0 / denom;
}


// КЛАС ДИХОТОМІЇ — реалізація
Dyhotomia_class::Dyhotomia_class()
{
    a   = 0.0;
    b   = 1.0;
    eps = 0.0001;
}

Dyhotomia_class::~Dyhotomia_class()
{
}

void Dyhotomia_class::setVolumes(double vol_a, double vol_b)
{
    a = vol_a;
    b = vol_b;
}

void Dyhotomia_class::setTolerance(double vol_eps)
{
    eps = vol_eps;
}

double Dyhotomia_class::f(double x)
{
    return func(x);
}

// Алгоритм дихотомії:
//  1. Перевіряємо f(a)*f(b) > 0 — якщо так, кореня немає
//  2. Повторюємо поки (b - a) > eps:
//       c = (a + b) / 2
//       якщо f(a)*f(c) <= 0 → b = c, інакше → a = c
//  3. x = (a + b) / 2
int Dyhotomia_class::count(double &x)
{
    if (f(a) * f(b) > 0)
    {
        std::cout << "Немає розв'язку на проміжку ["
                  << a << "; " << b << "]" << std::endl;
        return 1;
    }

    double loc_a = a;
    double loc_b = b;
    double c;

    while ((loc_b - loc_a) > eps)
    {
        c = (loc_a + loc_b) / 2.0;

        if (f(loc_a) * f(c) <= 0)
            loc_b = c;
        else
            loc_a = c;
    }

    x = (loc_a + loc_b) / 2.0;
    return 0;
}


// КЛАС НЬЮТОНА
Newton_class::Newton_class()
{
    a   = 0.0;
    b   = 0.8;
    eps = 0.0001;
}

Newton_class::~Newton_class()
{
}

void Newton_class::setVolumes(double vol_a, double vol_b)
{
    a = vol_a;
    b = vol_b;
}

void Newton_class::setTolerance(double vol_eps)
{
    eps = vol_eps;
}

double Newton_class::f(double x)
{
    return func(x);
}

// Числова похідна методом скінченних різниць:
//   f'(x) ≈ ( f(x + Δx) - f(x) ) / Δx
double Newton_class::df(double x)
{
    double dx = eps / 10.0;
    return (f(x + dx) - f(x)) / dx;
}

// Алгоритм Ньютона:
//  1. Перевіряємо f(a)*f(b) > 0 — якщо так, кореня немає
//  2. Початкове наближення x0 = середина [a, b]
//  3. Повторюємо: x_{n+1} = x_n - f(x_n) / f'(x_n)
//     поки |x_{n+1} - x_n| >= eps
//  4. Перевірка: f'(x) = 0 → ділення на 0!
int Newton_class::count(double &x)
{
    if (f(a) * f(b) > 0)
    {
        std::cout << "Немає розв'язку на проміжку ["
                  << a << "; " << b << "]" << std::endl;
        return 2;
    }

    double x_cur  = (a + b) / 2.0;
    double x_next;

    for (int i = 0; i < 10000; i++)
    {
        double derivative = df(x_cur);

        if (fabs(derivative) < 1e-12)
        {
            std::cout << "Похідна дорівнює 0, метод не працює в цій точці." << std::endl;
            return 1;
        }

        x_next = x_cur - f(x_cur) / derivative;

        if (fabs(x_next - x_cur) < eps)
        {
            x = x_next;
            return 0;
        }

        x_cur = x_next;
    }

    x = x_cur;
    return 0;
}


// ФУНКЦІЯ solve()
void solve()
{
    double a   = 0.0;
    double b   = 0.8;
    double eps = 0.0001;

    double x_dyh    = 0.0;
    double x_newton = 0.0;
    int    err      = 0;

    std::cout << "  f(x) = x - 1/(3-sin(3.6x))" << std::endl;
    std::cout << "  Проміжок: [" << a << "; " << b << "]" << std::endl;
    std::cout << "  Точність: " << eps << std::endl;

    //Метод дихотомії
    std::cout << "\n  Метод дихотомії" << std::endl;

    Dyhotomia_class *dyh = new Dyhotomia_class();
    dyh->setVolumes(a, b);
    dyh->setTolerance(eps);
    err = dyh->count(x_dyh);

    if (err == 0)
        std::cout << "  Корінь знайдено: x = "
                  << std::fixed << std::setprecision(6) << x_dyh << std::endl;
    else
        std::cout << "Помилка дихотомії: код " << err << std::endl;

    delete dyh;

    // Метод Ньютона
    std::cout << "\n  Метод Ньютона" << std::endl;

    Newton_class *newton = new Newton_class();
    newton->setVolumes(a, b);
    newton->setTolerance(eps);
    err = newton->count(x_newton);

    if (err == 0)
        std::cout << "  Корінь знайдено: x = "
                  << std::fixed << std::setprecision(6) << x_newton << std::endl;
    else
        std::cout << "Помилка методу Ньютона: код " << err << std::endl;

    delete newton;

    // Порівняння 
    std::cout << "  Порівняння результатів:" << std::endl;
    std::cout << "  Дихотомія:     x = " << std::setprecision(6) << x_dyh    << std::endl;
    std::cout << "  Метод Ньютона: x = " << std::setprecision(6) << x_newton << std::endl;
    std::cout << "  Різниця:   |Δx| = "  << std::setprecision(8) << fabs(x_dyh - x_newton) << std::endl;

             
}