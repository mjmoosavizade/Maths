#pragma once
#include "core/Expression.h"
#include <vector>
#include <string>

namespace Examples {

class BasicDerivative {
public:
    // Run basic derivative examples
    static void runExamples();
    
    // Test polynomial derivatives
    static void testPolynomialDerivatives();
    
    // Test trigonometric derivatives
    static void testTrigonometricDerivatives();
    
    // Test logarithmic derivatives
    static void testLogarithmicDerivatives();
    
    // Test composite functions (chain rule)
    static void testChainRule();
    
private:
    // Helper function to display expression and its derivative
    static void displayDerivative(const std::string& description, 
                                 MathLib::ExprPtr expr, 
                                 double testPoint = 1.0);
    
    // Numerical derivative for verification
    static double numericalDerivative(MathLib::ExprPtr expr, double x, double h = 1e-8);
};

} // namespace Examples