#include <iostream>
#include <cmath>
#include "examples/BasicDerivative.h"
#include "examples/ProductRule.h"
#include "core/Expression.h"
#include "core/ExpressionParser.h"

using namespace MathLib;

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "    Mathematical Expression Library    " << std::endl;
    std::cout << "    Symbolic Differentiation Demo      " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
    
    // Quick demonstration
    std::cout << "=== Quick Demo ===" << std::endl;
    
    // Create f(x) = x^3 + 2x^2 - 5x + 1
    auto x = variable();
    auto polynomial = add(
        add(
            add(
                power(x, constant(3)),                    // x^3
                multiply(constant(2), power(x, constant(2))) // + 2x^2
            ),
            multiply(constant(-5), x)                     // - 5x
        ),
        constant(1)                                       // + 1
    );
    
    std::cout << "Expression: f(x) = " << polynomial->toString() << std::endl;
    
    auto derivative = polynomial->derivative()->simplify();
    std::cout << "Derivative: f'(x) = " << derivative->toString() << std::endl;
    
    double test_x = 2.0;
    std::cout << "At x = " << test_x << ":" << std::endl;
    std::cout << "  f(x) = " << polynomial->evaluate(test_x) << std::endl;
    std::cout << "  f'(x) = " << derivative->evaluate(test_x) << std::endl;
    std::cout << std::endl;
    
    // Trigonometric example
    std::cout << "=== Trigonometric Example ===" << std::endl;
    auto trig_expr = multiply(sin(variable()), cos(variable()));
    std::cout << "Expression: g(x) = " << trig_expr->toString() << std::endl;
    
    auto trig_derivative = trig_expr->derivative()->simplify();
    std::cout << "Derivative: g'(x) = " << trig_derivative->toString() << std::endl;
    
    double trig_x = 3.14159265359/4;  // π/4
    std::cout << "At x = π/4:" << std::endl;
    std::cout << "  g(x) = " << trig_expr->evaluate(trig_x) << std::endl;
    std::cout << "  g'(x) = " << trig_derivative->evaluate(trig_x) << std::endl;
    std::cout << std::endl;
    
    // ExpressionParser demo
    std::cout << "=== ExpressionParser Demo ===" << std::endl;
    std::string exprStr = "sin(x^2) + 2*x - 5";
    std::cout << "Parsing: " << exprStr << std::endl;
    auto parsed = ExpressionParser::parse(exprStr);
    std::cout << "Parsed Expression: " << parsed->toString() << std::endl;
    auto parsed_deriv = parsed->derivative()->simplify();
    std::cout << "Parsed Derivative: " << parsed_deriv->toString() << std::endl;
    std::cout << "At x = 2:" << std::endl;
    std::cout << "  f(x) = " << parsed->evaluate(2.0) << std::endl;
    std::cout << "  f'(x) = " << parsed_deriv->evaluate(2.0) << std::endl;
    std::cout << std::endl;
    
    std::cout << "Demo completed successfully!" << std::endl;
    std::cout << "Run './math_examples' for the full interactive version." << std::endl;
    
    return 0;
}
