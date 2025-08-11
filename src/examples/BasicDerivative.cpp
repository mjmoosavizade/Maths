#include "examples/BasicDerivative.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace MathLib;

namespace Examples {

void BasicDerivative::runExamples() {
    std::cout << "=== Basic Derivative Examples ===" << std::endl;
    std::cout << std::endl;
    
    testPolynomialDerivatives();
    std::cout << std::endl;
    
    testTrigonometricDerivatives();
    std::cout << std::endl;
    
    testLogarithmicDerivatives();
    std::cout << std::endl;
    
    testChainRule();
}

void BasicDerivative::testPolynomialDerivatives() {
    std::cout << "--- Polynomial Derivatives ---" << std::endl;
    
    // f(x) = x
    auto f1 = variable();
    displayDerivative("f(x) = x", f1);
    
    // f(x) = x^2
    auto f2 = power(variable(), constant(2));
    displayDerivative("f(x) = x^2", f2);
    
    // f(x) = x^3
    auto f3 = power(variable(), constant(3));
    displayDerivative("f(x) = x^3", f3);
    
    // f(x) = 3x^2 + 2x + 1
    auto f4 = add(
        add(
            multiply(constant(3), power(variable(), constant(2))),
            multiply(constant(2), variable())
        ),
        constant(1)
    );
    displayDerivative("f(x) = 3x^2 + 2x + 1", f4);
}

void BasicDerivative::testTrigonometricDerivatives() {
    std::cout << "--- Trigonometric Derivatives ---" << std::endl;
    
    // f(x) = sin(x)
    auto f1 = sin(variable());
    displayDerivative("f(x) = sin(x)", f1, M_PI/4);
    
    // f(x) = cos(x)
    auto f2 = cos(variable());
    displayDerivative("f(x) = cos(x)", f2, M_PI/4);
    
    // f(x) = sin(x) * cos(x)
    auto f3 = multiply(sin(variable()), cos(variable()));
    displayDerivative("f(x) = sin(x) * cos(x)", f3, M_PI/4);
}

void BasicDerivative::testLogarithmicDerivatives() {
    std::cout << "--- Logarithmic Derivatives ---" << std::endl;
    
    // f(x) = ln(x)
    auto f1 = ln(variable());
    displayDerivative("f(x) = ln(x)", f1, 2.0);
    
    // f(x) = x * ln(x)
    auto f2 = multiply(variable(), ln(variable()));
    displayDerivative("f(x) = x * ln(x)", f2, 2.0);
}

void BasicDerivative::testChainRule() {
    std::cout << "--- Chain Rule Examples ---" << std::endl;
    
    // f(x) = sin(x^2)
    auto f1 = sin(power(variable(), constant(2)));
    displayDerivative("f(x) = sin(x^2)", f1);
    
    // f(x) = ln(sin(x))
    auto f2 = ln(sin(variable()));
    displayDerivative("f(x) = ln(sin(x))", f2, M_PI/4);
    
    // f(x) = (x^2 + 1)^3
    auto f3 = power(
        add(power(variable(), constant(2)), constant(1)),
        constant(3)
    );
    displayDerivative("f(x) = (x^2 + 1)^3", f3);
}

void BasicDerivative::displayDerivative(const std::string& description, 
                                       ExprPtr expr, 
                                       double testPoint) {
    std::cout << description << std::endl;
    std::cout << "Expression: " << expr->toString() << std::endl;
    
    auto derivative = expr->derivative()->simplify();
    std::cout << "Derivative: " << derivative->toString() << std::endl;
    
    double analyticalValue = derivative->evaluate(testPoint);
    double numericalValue = numericalDerivative(expr, testPoint);
    
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "At x = " << testPoint << ":" << std::endl;
    std::cout << "  f(x) = " << expr->evaluate(testPoint) << std::endl;
    std::cout << "  f'(x) analytical = " << analyticalValue << std::endl;
    std::cout << "  f'(x) numerical  = " << numericalValue << std::endl;
    std::cout << "  Error = " << std::abs(analyticalValue - numericalValue) << std::endl;
    std::cout << std::endl;
}

double BasicDerivative::numericalDerivative(ExprPtr expr, double x, double h) {
    return (expr->evaluate(x + h) - expr->evaluate(x - h)) / (2.0 * h);
}

} // namespace Examples