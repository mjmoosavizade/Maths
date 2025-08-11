#include <iostream>
#include <string>
#include "examples/BasicDerivative.h"
#include "examples/ProductRule.h"
#include "core/Expression.h"

using namespace MathLib;

void printHeader() {
    std::cout << "========================================" << std::endl;
    std::cout << "    Mathematical Expression Library    " << std::endl;
    std::cout << "    Symbolic Differentiation Engine    " << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << std::endl;
}

void printMenu() {
    std::cout << "Choose an option:" << std::endl;
    std::cout << "1. Basic Derivative Examples" << std::endl;
    std::cout << "2. Product Rule Examples" << std::endl;
    std::cout << "3. Interactive Expression Builder" << std::endl;
    std::cout << "4. Run All Examples" << std::endl;
    std::cout << "0. Exit" << std::endl;
    std::cout << "Enter your choice: ";
}

void interactiveExpressionBuilder() {
    std::cout << "=== Interactive Expression Builder ===" << std::endl;
    std::cout << "Let's build and differentiate some expressions!" << std::endl;
    std::cout << std::endl;
    
    // Example 1: Build f(x) = x^3 + 2x^2 - 5x + 1
    std::cout << "Example: Building f(x) = x^3 + 2x^2 - 5x + 1" << std::endl;
    
    auto x = variable();
    auto term1 = power(x, constant(3));                    // x^3
    auto term2 = multiply(constant(2), power(x, constant(2))); // 2x^2
    auto term3 = multiply(constant(-5), x);                // -5x
    auto term4 = constant(1);                              // 1
    
    auto polynomial = add(add(add(term1, term2), term3), term4);
    
    std::cout << "Expression: " << polynomial->toString() << std::endl;
    
    auto derivative = polynomial->derivative()->simplify();
    std::cout << "Derivative: " << derivative->toString() << std::endl;
    
    // Test at a few points
    std::cout << std::endl << "Evaluation at different points:" << std::endl;
    for (double x_val : {0.0, 1.0, 2.0, -1.0}) {
        std::cout << "x = " << x_val 
                  << ": f(x) = " << polynomial->evaluate(x_val)
                  << ", f'(x) = " << derivative->evaluate(x_val) << std::endl;
    }
    
    std::cout << std::endl;
    
    // Example 2: Build f(x) = sin(x^2) * ln(x)
    std::cout << "Example: Building f(x) = sin(x^2) * ln(x)" << std::endl;
    
    auto complex_expr = multiply(
        sin(power(x, constant(2))),
        ln(x)
    );
    
    std::cout << "Expression: " << complex_expr->toString() << std::endl;
    
    auto complex_derivative = complex_expr->derivative()->simplify();
    std::cout << "Derivative: " << complex_derivative->toString() << std::endl;
    
    // Test at x = 2
    double test_x = 2.0;
    std::cout << std::endl << "At x = " << test_x << ":" << std::endl;
    std::cout << "f(x) = " << complex_expr->evaluate(test_x) << std::endl;
    std::cout << "f'(x) = " << complex_derivative->evaluate(test_x) << std::endl;
    
    std::cout << std::endl;
}

int main() {
    printHeader();
    
    int choice;
    do {
        printMenu();
        std::cin >> choice;
        std::cout << std::endl;
        
        switch (choice) {
            case 1:
                Examples::BasicDerivative::runExamples();
                break;
                
            case 2:
                Examples::ProductRule::runExamples();
                break;
                
            case 3:
                interactiveExpressionBuilder();
                break;
                
            case 4:
                Examples::BasicDerivative::runExamples();
                std::cout << std::endl;
                Examples::ProductRule::runExamples();
                std::cout << std::endl;
                interactiveExpressionBuilder();
                break;
                
            case 0:
                std::cout << "Thank you for using the Mathematical Expression Library!" << std::endl;
                break;
                
            default:
                std::cout << "Invalid choice. Please try again." << std::endl;
                break;
        }
        
        if (choice != 0) {
            std::cout << std::endl;
            std::cout << "Press Enter to continue...";
            std::cin.ignore();
            std::cin.get();
            std::cout << std::endl;
        }
        
    } while (choice != 0);
    
    return 0;
}