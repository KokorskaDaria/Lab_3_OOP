#ifndef DYHOTOMIA_CLASS_H
#define DYHOTOMIA_CLASS_H

// Варіант 3: f(x) = x - 1/(3 - sin(3.6*x)),  проміжок [0; 0.8]

// Клас методу дихотомії (поділу відрізку навпіл)
class Dyhotomia_class
{
public:
    Dyhotomia_class(void);
    ~Dyhotomia_class(void);

    void setVolumes(double vol_a, double vol_b);
    void setTolerance(double vol_eps);

    // Повертає 0 — успіх, 1 — немає кореня на проміжку
    int count(double &x);

private:
    double a;
    double b;
    double eps;

    double f(double x);
};

// Клас методу Ньютона (метод дотичних)
class Newton_class
{
public:
    Newton_class(void);
    ~Newton_class(void);

    void setVolumes(double vol_a, double vol_b);
    void setTolerance(double vol_eps);

    // Повертає 0 — успіх, 1 — f'(x)=0, 2 — немає кореня
    int count(double &x);

private:
    double a;
    double b;
    double eps;

    double f(double x);
    double df(double x);
};

// Оголошення головної функції програми
void solve();

#endif