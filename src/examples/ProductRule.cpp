#include "examples/ProductRule.h"
#include <iostream>
#include <iomanip>
#include <cmath>

using namespace MathLib;

namespace Examples {

void ProductRule::runExamples() {
    std::cout << "=== Product Rule Examples ===" << std::endl;
    std::cout << "The product rule states: (f*g)' = f'*g + f*g'" << std::endl;
    std::cout << std::endl;
    
    testBasicProductRule();
    std::cout << std::endl;
    
    testPolynomialProducts();
    std::cout << std::endl;
    
    testTrigonometricProducts();
    std::cout << std::endl;
    
    testMixedProducts();
    std::cout << std::endl;
    
    testTripleProduct();
}

void ProductRule::testBasicProductRule() {
    std::cout << "--- Basic Product Rule ---" << std::endl;
    
    // f(x) = x, g(x) = x
    auto f1 = variable();
    auto g1 = variable();
    demonstrateProductRule("f(x) = x, g(x) = x", f1, g1);
    
    // f(x) = x, g(x) = x^2
    auto f2 = variable();
    auto g2 = power(variable(), constant(2));
    demonstrateProductRule("f(x) = x, g(x) = x^2", f2, g2);
}

void ProductRule::testPolynomialProducts() {
    std::cout << "--- Polynomial Products ---" << std::endl;
    
    // f(x) = x^2, g(x) = x^3
    auto f1 = power(variable(), constant(2));
    auto g1 = power(variable(), constant(3));
    demonstrateProductRule("f(x) = x^2, g(x) = x^3", f1, g1);
    
    // f(x) = 2x + 1, g(x) = 3x^2 - 2
    auto f2 = add(multiply(constant(2), variable()), constant(1));
    auto g2 = add(multiply(constant(3), power(variable(), constant(2))), constant(-2));
    demonstrateProductRule("f(x) = 2x + 1, g(x) = 3x^2 - 2", f2, g2);
}

void ProductRule::testTrigonometricProducts() {
    std::cout << "--- Trigonometric Products ---" << std::endl;
    
    // f(x) = sin(x), g(x) = cos(x)
    auto f1 = sin(variable());
    auto g1 = cos(variable());
    demonstrateProductRule("f(x) = sin(x), g(x) = cos(x)", f1, g1, M_PI/4);
    
    // f(x) = x, g(x) = sin(x)
    auto f2 = variable();
    auto g2 = sin(variable());
    demonstrateProductRule("f(x) = x, g(x) = sin(x)", f2, g2, M_PI/4);
}

void ProductRule::testMixedProducts() {
    std::cout << "--- Mixed Function Products ---" << std::endl;
    
    // f(x) = x^2, g(x) = ln(x)
    auto f1 = power(variable(), constant(2));
    auto g1 = ln(variable());
    demonstrateProductRule("f(x) = x^2, g(x) = ln(x)", f1, g1, 2.0);
    
    // f(x) = sin(x), g(x) = ln(x)
    auto f2 = sin(variable());
    auto g2 = ln(variable());
    demonstrateProductRule("f(x) = sin(x), g(x) = ln(x)", f2, g2, 2.0);
}

void ProductRule::testTripleProduct() {
    std::cout << "--- Triple Product Rule ---" << std::endl;
    std::cout << "For three functions: (f*g*h)' = f'*g*h + f*g'*h + f*g*h'" << std::endl;
    std::cout << std::endl;
    
    // f(x) = x, g(x) = x^2, h(x) = x^3
    auto f = variable();
    auto g = power(variable(), constant(2));
    auto h = power(variable(), constant(3));
    demonstrateTripleProduct("f(x) = x, g(x) = x^2, h(x) = x^3", f, g, h);
    
    // f(x) = sin(x), g(x) = cos(x), h(x) = x
    auto f2 = sin(variable());
    auto g2 = cos(variable());
    auto h2 = variable();
    demonstrateTripleProduct("f(x) = sin(x), g(x) = cos(x), h(x) = x", f2, g2, h2, M_PI/4);
}

void ProductRule::demonstrateProductRule(const std::string& description,
                                        ExprPtr f,
                                        ExprPtr g,
                                        double testPoint) {
    std::cout << description << std::endl;
    
    // Create the product
    auto product = multiply(f, g);
    
    // Get derivatives
    auto fPrime = f->derivative()->simplify();
    auto gPrime = g->derivative()->simplify();
    auto productDerivative = product->derivative()->simplify();
    
    std::cout << "f(x) = " << f->toString() << std::endl;
    std::cout << "g(x) = " << g->toString() << std::endl;
    std::cout << "f'(x) = " << fPrime->toString() << std::endl;
    std::cout << "g'(x) = " << gPrime->toString() << std::endl;
    std::cout << std::endl;
    
    std::cout << "Product: (f*g)(x) = " << product->toString() << std::endl;
    std::cout << "Product derivative: (f*g)'(x) = " << productDerivative->toString() << std::endl;
    std::cout << std::endl;
    
    // Manual calculation of product rule
    auto manualDerivative = add(
        multiply(fPrime, g),
        multiply(f, gPrime)
    )->simplify();
    
    std::cout << "Manual product rule: f'*g + f*g' = " << manualDerivative->toString() << std::endl;
    std::cout << std::endl;
    
    // Evaluate at test point
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "At x = " << testPoint << ":" << std::endl;
    std::cout << "  f(x) = " << f->evaluate(testPoint) << std::endl;
    std::cout << "  g(x) = " << g->evaluate(testPoint) << std::endl;
    std::cout << "  f'(x) = " << fPrime->evaluate(testPoint) << std::endl;
    std::cout << "  g'(x) = " << gPrime->evaluate(testPoint) << std::endl;
    std::cout << "  (f*g)(x) = " << product->evaluate(testPoint) << std::endl;
    std::cout << "  (f*g)'(x) = " << productDerivative->evaluate(testPoint) << std::endl;
    std::cout << "  Manual calculation = " << manualDerivative->evaluate(testPoint) << std::endl;
    std::cout << std::endl;
}

void ProductRule::demonstrateTripleProduct(const std::string& description,
                                          ExprPtr f,
                                          ExprPtr g,
                                          ExprPtr h,
                                          double testPoint) {
    std::cout << description << std::endl;
    
    // Create the triple product as (f*g)*h
    auto tripleProduct = multiply(multiply(f, g), h);
    
    // Get derivatives
    auto fPrime = f->derivative()->simplify();
    auto gPrime = g->derivative()->simplify();
    auto hPrime = h->derivative()->simplify();
    auto tripleDerivative = tripleProduct->derivative()->simplify();
    
    std::cout << "f(x) = " << f->toString() << std::endl;
    std::cout << "g(x) = " << g->toString() << std::endl;
    std::cout << "h(x) = " << h->toString() << std::endl;
    std::cout << std::endl;
    
    std::cout << "Triple product: (f*g*h)(x) = " << tripleProduct->toString() << std::endl;
    std::cout << "Derivative: (f*g*h)'(x) = " << tripleDerivative->toString() << std::endl;
    std::cout << std::endl;
    
    // Manual calculation of triple product rule
    auto manualTripleDerivative = add(
        add(
            multiply(multiply(fPrime, g), h),
            multiply(multiply(f, gPrime), h)
        ),
        multiply(multiply(f, g), hPrime)
    )->simplify();
    
    std::cout << "Manual triple rule: f'*g*h + f*g'*h + f*g*h' = " 
              << manualTripleDerivative->toString() << std::endl;
    std::cout << std::endl;
    
    // Evaluate at test point
    std::cout << std::fixed << std::setprecision(6);
    std::cout << "At x = " << testPoint << ":" << std::endl;
    std::cout << "  (f*g*h)(x) = " << tripleProduct->evaluate(testPoint) << std::endl;
    std::cout << "  (f*g*h)'(x) = " << tripleDerivative->evaluate(testPoint) << std::endl;
    std::cout << "  Manual calculation = " << manualTripleDerivative->evaluate(testPoint) << std::endl;
    std::cout << std::endl;
}

} // namespace Examples