#pragma once
#include <memory>
#include <string>
#include <vector>
#include <functional>

namespace MathLib {

// Forward declarations
class Expression;
using ExprPtr = std::shared_ptr<Expression>;

// Base class for mathematical expressions
class Expression {
public:
    virtual ~Expression() = default;
    
    // Evaluate the expression at a given point
    virtual double evaluate(double x) const = 0;
    
    // Get the derivative of this expression
    virtual ExprPtr derivative() const = 0;
    
    // Convert to string representation
    virtual std::string toString() const = 0;
    
    // Simplify the expression
    virtual ExprPtr simplify() const = 0;
    
    // Clone the expression
    virtual ExprPtr clone() const = 0;
};

// Constant expression
class Constant : public Expression {
private:
    double value;
    
public:
    explicit Constant(double val) : value(val) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
    
    double getValue() const { return value; }
};

// Variable expression (typically 'x')
class Variable : public Expression {
public:
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Binary operations
class BinaryOp : public Expression {
protected:
    ExprPtr left, right;
    
public:
    BinaryOp(ExprPtr l, ExprPtr r) : left(std::move(l)), right(std::move(r)) {}
    
    const ExprPtr& getLeft() const { return left; }
    const ExprPtr& getRight() const { return right; }
};

// Addition
class Add : public BinaryOp {
public:
    Add(ExprPtr l, ExprPtr r) : BinaryOp(std::move(l), std::move(r)) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Multiplication
class Multiply : public BinaryOp {
public:
    Multiply(ExprPtr l, ExprPtr r) : BinaryOp(std::move(l), std::move(r)) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Power function
class Power : public BinaryOp {
public:
    Power(ExprPtr base, ExprPtr exp) : BinaryOp(std::move(base), std::move(exp)) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Unary functions
class UnaryFunction : public Expression {
protected:
    ExprPtr operand;
    
public:
    explicit UnaryFunction(ExprPtr op) : operand(std::move(op)) {}
    
    const ExprPtr& getOperand() const { return operand; }
};

// Sine function
class Sin : public UnaryFunction {
public:
    explicit Sin(ExprPtr op) : UnaryFunction(std::move(op)) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Cosine function
class Cos : public UnaryFunction {
public:
    explicit Cos(ExprPtr op) : UnaryFunction(std::move(op)) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Natural logarithm
class Ln : public UnaryFunction {
public:
    explicit Ln(ExprPtr op) : UnaryFunction(std::move(op)) {}
    
    double evaluate(double x) const override;
    ExprPtr derivative() const override;
    std::string toString() const override;
    ExprPtr simplify() const override;
    ExprPtr clone() const override;
};

// Helper functions for creating expressions
ExprPtr constant(double value);
ExprPtr variable();
ExprPtr add(ExprPtr left, ExprPtr right);
ExprPtr multiply(ExprPtr left, ExprPtr right);
ExprPtr power(ExprPtr base, ExprPtr exponent);
ExprPtr sin(ExprPtr operand);
ExprPtr cos(ExprPtr operand);
ExprPtr ln(ExprPtr operand);

} // namespace MathLib
