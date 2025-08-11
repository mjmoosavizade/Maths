#include "core/Expression.h"
#include <cmath>
#include <sstream>

namespace MathLib {

// Constant implementation
double Constant::evaluate(double x) const {
    (void)x; // Suppress unused parameter warning
    return value;
}

ExprPtr Constant::derivative() const {
    return std::make_shared<Constant>(0.0);
}

std::string Constant::toString() const {
    std::ostringstream oss;
    oss << value;
    return oss.str();
}

ExprPtr Constant::simplify() const {
    return clone();
}

ExprPtr Constant::clone() const {
    return std::make_shared<Constant>(value);
}

// Variable implementation
double Variable::evaluate(double x) const {
    return x;
}

ExprPtr Variable::derivative() const {
    return std::make_shared<Constant>(1.0);
}

std::string Variable::toString() const {
    return "x";
}

ExprPtr Variable::simplify() const {
    return clone();
}

ExprPtr Variable::clone() const {
    return std::make_shared<Variable>();
}

// Add implementation
double Add::evaluate(double x) const {
    return left->evaluate(x) + right->evaluate(x);
}

ExprPtr Add::derivative() const {
    return std::make_shared<Add>(left->derivative(), right->derivative());
}

std::string Add::toString() const {
    return "(" + left->toString() + " + " + right->toString() + ")";
}

ExprPtr Add::simplify() const {
    auto l = left->simplify();
    auto r = right->simplify();
    
    // Check if both are constants
    auto lConst = std::dynamic_pointer_cast<Constant>(l);
    auto rConst = std::dynamic_pointer_cast<Constant>(r);
    
    if (lConst && rConst) {
        return std::make_shared<Constant>(lConst->getValue() + rConst->getValue());
    }
    
    // Check for adding zero
    if (lConst && lConst->getValue() == 0.0) return r;
    if (rConst && rConst->getValue() == 0.0) return l;
    
    return std::make_shared<Add>(l, r);
}

ExprPtr Add::clone() const {
    return std::make_shared<Add>(left->clone(), right->clone());
}

// Multiply implementation
double Multiply::evaluate(double x) const {
    return left->evaluate(x) * right->evaluate(x);
}

ExprPtr Multiply::derivative() const {
    // Product rule: (f*g)' = f'*g + f*g'
    return std::make_shared<Add>(
        std::make_shared<Multiply>(left->derivative(), right),
        std::make_shared<Multiply>(left, right->derivative())
    );
}

std::string Multiply::toString() const {
    return "(" + left->toString() + " * " + right->toString() + ")";
}

ExprPtr Multiply::simplify() const {
    auto l = left->simplify();
    auto r = right->simplify();
    
    auto lConst = std::dynamic_pointer_cast<Constant>(l);
    auto rConst = std::dynamic_pointer_cast<Constant>(r);
    
    if (lConst && rConst) {
        return std::make_shared<Constant>(lConst->getValue() * rConst->getValue());
    }
    
    // Check for multiplying by zero
    if ((lConst && lConst->getValue() == 0.0) || (rConst && rConst->getValue() == 0.0)) {
        return std::make_shared<Constant>(0.0);
    }
    
    // Check for multiplying by one
    if (lConst && lConst->getValue() == 1.0) return r;
    if (rConst && rConst->getValue() == 1.0) return l;
    
    return std::make_shared<Multiply>(l, r);
}

ExprPtr Multiply::clone() const {
    return std::make_shared<Multiply>(left->clone(), right->clone());
}

// Power implementation
double Power::evaluate(double x) const {
    return std::pow(left->evaluate(x), right->evaluate(x));
}

ExprPtr Power::derivative() const {
    // For f(x)^g(x), derivative is f^g * (g'*ln(f) + g*f'/f)
    auto f = left;
    auto g = right;
    auto fprime = f->derivative();
    auto gprime = g->derivative();
    
    return std::make_shared<Multiply>(
        std::make_shared<Power>(f, g),
        std::make_shared<Add>(
            std::make_shared<Multiply>(gprime, std::make_shared<Ln>(f)),
            std::make_shared<Multiply>(g, std::make_shared<Multiply>(fprime, 
                std::make_shared<Power>(f, std::make_shared<Constant>(-1.0))))
        )
    );
}

std::string Power::toString() const {
    return "(" + left->toString() + "^" + right->toString() + ")";
}

ExprPtr Power::simplify() const {
    auto base = left->simplify();
    auto exp = right->simplify();
    
    auto expConst = std::dynamic_pointer_cast<Constant>(exp);
    
    // x^0 = 1
    if (expConst && expConst->getValue() == 0.0) {
        return std::make_shared<Constant>(1.0);
    }
    
    // x^1 = x
    if (expConst && expConst->getValue() == 1.0) {
        return base;
    }
    
    auto baseConst = std::dynamic_pointer_cast<Constant>(base);
    if (baseConst && expConst) {
        return std::make_shared<Constant>(std::pow(baseConst->getValue(), expConst->getValue()));
    }
    
    return std::make_shared<Power>(base, exp);
}

ExprPtr Power::clone() const {
    return std::make_shared<Power>(left->clone(), right->clone());
}

// Sin implementation
double Sin::evaluate(double x) const {
    return std::sin(operand->evaluate(x));
}

ExprPtr Sin::derivative() const {
    // Chain rule: (sin(f))' = cos(f) * f'
    return std::make_shared<Multiply>(
        std::make_shared<Cos>(operand),
        operand->derivative()
    );
}

std::string Sin::toString() const {
    return "sin(" + operand->toString() + ")";
}

ExprPtr Sin::simplify() const {
    return std::make_shared<Sin>(operand->simplify());
}

ExprPtr Sin::clone() const {
    return std::make_shared<Sin>(operand->clone());
}

// Cos implementation
double Cos::evaluate(double x) const {
    return std::cos(operand->evaluate(x));
}

ExprPtr Cos::derivative() const {
    // Chain rule: (cos(f))' = -sin(f) * f'
    return std::make_shared<Multiply>(
        std::make_shared<Constant>(-1.0),
        std::make_shared<Multiply>(
            std::make_shared<Sin>(operand),
            operand->derivative()
        )
    );
}

std::string Cos::toString() const {
    return "cos(" + operand->toString() + ")";
}

ExprPtr Cos::simplify() const {
    return std::make_shared<Cos>(operand->simplify());
}

ExprPtr Cos::clone() const {
    return std::make_shared<Cos>(operand->clone());
}

// Ln implementation
double Ln::evaluate(double x) const {
    return std::log(operand->evaluate(x));
}

ExprPtr Ln::derivative() const {
    // Chain rule: (ln(f))' = f'/f
    return std::make_shared<Multiply>(
        operand->derivative(),
        std::make_shared<Power>(operand, std::make_shared<Constant>(-1.0))
    );
}

std::string Ln::toString() const {
    return "ln(" + operand->toString() + ")";
}

ExprPtr Ln::simplify() const {
    return std::make_shared<Ln>(operand->simplify());
}

ExprPtr Ln::clone() const {
    return std::make_shared<Ln>(operand->clone());
}

// Helper functions
ExprPtr constant(double value) {
    return std::make_shared<Constant>(value);
}

ExprPtr variable() {
    return std::make_shared<Variable>();
}

ExprPtr add(ExprPtr left, ExprPtr right) {
    return std::make_shared<Add>(std::move(left), std::move(right));
}

ExprPtr multiply(ExprPtr left, ExprPtr right) {
    return std::make_shared<Multiply>(std::move(left), std::move(right));
}

ExprPtr power(ExprPtr base, ExprPtr exponent) {
    return std::make_shared<Power>(std::move(base), std::move(exponent));
}

ExprPtr sin(ExprPtr operand) {
    return std::make_shared<Sin>(std::move(operand));
}

ExprPtr cos(ExprPtr operand) {
    return std::make_shared<Cos>(std::move(operand));
}

ExprPtr ln(ExprPtr operand) {
    return std::make_shared<Ln>(std::move(operand));
}

} // namespace MathLib
