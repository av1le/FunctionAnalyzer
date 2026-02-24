#include "numericalmethods.h"
#include <cmath>
#include <algorithm>
#include <limits>

std::vector<double> NumericalMethods::findRoots(
    std::function<double(double)> func,
    double xMin, double xMax, int maxRoots) {
    
    std::vector<double> roots;
    const int steps = 100;
    const double step = (xMax - xMin) / steps;
    const double tolerance = 1e-6;
    
    for (int i = 0; i < steps && roots.size() < maxRoots; i++) {
        double x1 = xMin + i * step;
        double x2 = x1 + step;
        
        try {
            double y1 = func(x1);
            double y2 = func(x2);
            
            // Проверка смены знака
            if (y1 * y2 < 0) {
                double root = newtonRaphson(func, (x1 + x2) / 2.0);
                
                if (!std::isnan(root) && root >= xMin && root <= xMax) {
                    // Проверка дублирования
                    bool isDuplicate = false;
                    for (double r : roots) {
                        if (std::abs(r - root) < tolerance) {
                            isDuplicate = true;
                            break;
                        }
                    }
                    if (!isDuplicate) {
                        roots.push_back(root);
                    }
                }
            }
        } catch (...) {
            continue;
        }
    }
    
    std::sort(roots.begin(), roots.end());
    return roots;
}

std::vector<NumericalMethods::Extremum> NumericalMethods::findExtremums(
    std::function<double(double)> func,
    double xMin, double xMax) {
    
    std::vector<Extremum> extremums;
    const int steps = 200;
    const double step = (xMax - xMin) / steps;
    const double h = 1e-5;
    
    for (int i = 1; i < steps - 1; i++) {
        double x = xMin + i * step;
        
        try {
            double deriv1 = derivative(func, x, h);
            
            // Проверка на экстремум (производная близка к 0)
            if (std::abs(deriv1) < 0.01) {
                double deriv2 = (derivative(func, x + h, h) - deriv1) / h;
                
                Extremum ext;
                ext.x = x;
                ext.y = func(x);
                ext.isMinimum = (deriv2 > 0);
                
                extremums.push_back(ext);
            }
        } catch (...) {
            continue;
        }
    }
    
    return extremums;
}

double NumericalMethods::integrate(
    std::function<double(double)> func,
    double a, double b, int n) {
    
    if (n % 2 == 1) n++; // Должно быть четным
    
    const double h = (b - a) / n;
    double sum = func(a) + func(b);
    
    try {
        for (int i = 1; i < n; i++) {
            double x = a + i * h;
            double y = func(x);
            
            if (std::isnan(y) || std::isinf(y)) {
                return std::numeric_limits<double>::quiet_NaN();
            }
            
            if (i % 2 == 0) {
                sum += 2.0 * y;
            } else {
                sum += 4.0 * y;
            }
        }
        
        return (h / 3.0) * sum;
    } catch (...) {
        return std::numeric_limits<double>::quiet_NaN();
    }
}

double NumericalMethods::derivative(
    std::function<double(double)> func,
    double x, double h) {
    
    try {
        return (func(x + h) - func(x - h)) / (2.0 * h);
    } catch (...) {
        return std::numeric_limits<double>::quiet_NaN();
    }
}

std::vector<std::pair<double, double>> NumericalMethods::findIntersections(
    std::function<double(double)> f1,
    std::function<double(double)> f2,
    double xMin, double xMax) {
    
    auto diffFunc = [&](double x) {
        return f1(x) - f2(x);
    };
    
    std::vector<double> roots = findRoots(diffFunc, xMin, xMax);
    std::vector<std::pair<double, double>> intersections;
    
    for (double x : roots) {
        try {
            double y = f1(x);
            if (!std::isnan(y) && !std::isinf(y)) {
                intersections.push_back({x, y});
            }
        } catch (...) {
            continue;
        }
    }
    
    return intersections;
}

double NumericalMethods::newtonRaphson(
    std::function<double(double)> func,
    double x0, int maxIterations) {
    
    const double tolerance = 1e-7;
    const double h = 1e-5;
    double x = x0;
    
    for (int i = 0; i < maxIterations; i++) {
        try {
            double fx = func(x);
            double fpx = derivative(func, x, h);
            
            if (std::abs(fpx) < 1e-10) {
                break; // Производная слишком мала
            }
            
            double xNew = x - fx / fpx;
            
            if (std::abs(xNew - x) < tolerance) {
                return xNew;
            }
            
            x = xNew;
        } catch (...) {
            return std::numeric_limits<double>::quiet_NaN();
        }
    }
    
    return x;
}
