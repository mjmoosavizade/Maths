#pragma once
#include "core/Expression.h"
#include <vector>
#include <string>

namespace Examples {

class ProductRule {
public:
    // Run product rule examples
    static void runExamples();
    
    // Test basic product rule
    static void testBasicProductRule();
    
    // Test product rule with polynomials
    static void testPolynomialProducts();
    
    // Test product rule with trigonometric functions
    static void testTrigonometricProducts();
    
    // Test product rule with mixed functions
    static void testMixedProducts();
    
    // Test triple product rule
    static void testTripleProduct();
    
private:
    // Helper function to demonstrate product rule step by step
    static void demonstrateProductRule(const std::string& description,
                                     MathLib::ExprPtr f,
                                     MathLib::ExprPtr g,
                                     double testPoint = 1.0);
    
    // Create a triple product f*g*h and show its derivative
    static void demonstrateTripleProduct(const std::string& description,
                                       MathLib::ExprPtr f,
                                       MathLib::ExprPtr g,
                                       MathLib::ExprPtr h,
                                       double testPoint = 1.0);
};

} // namespace Examples