#pragma once
#include "core/Expression.h"
#include <string>
#include <memory>

namespace MathLib {

class ExpressionParser {
public:
    // Parse a string into an expression tree
    static ExprPtr parse(const std::string& exprStr);
};

} // namespace MathLib
