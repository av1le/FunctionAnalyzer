#ifndef NUMERICALMETHODS_H
#define NUMERICALMETHODS_H

#include <vector>
#include <functional>
#include <utility>

class NumericalMethods {
public:
    // Поиск корней методом Ньютона
    static std::vector<double> findRoots(
        std::function<double(double)> func,
        double xMin, double xMax, int maxRoots = 10);
    
    // Поиск экстремумов
    struct Extremum {
        double x;
        double y;
        bool isMinimum;
    };
    
    static std::vector<Extremum> findExtremums(
        std::function<double(double)> func,
        double xMin, double xMax);
    
    // Численное интегрирование (метод Симпсона)
    static double integrate(
        std::function<double(double)> func,
        double a, double b, int n = 1000);
    
    // Численное дифференцирование
    static double derivative(
        std::function<double(double)> func,
        double x, double h = 1e-5);
    
    // Точки пересечения двух функций
    static std::vector<std::pair<double, double>> findIntersections(
        std::function<double(double)> f1,
        std::function<double(double)> f2,
        double xMin, double xMax);
    
private:
    static double newtonRaphson(
        std::function<double(double)> func,
        double x0, int maxIterations = 100);
};

#endif // NUMERICALMETHODS_H
