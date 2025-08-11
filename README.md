# Mathematical Expression Library

A C++ library for symbolic mathematical computation with automatic differentiation capabilities.

## Features

### 🧮 **Core Mathematical Operations**
- **Symbolic Differentiation**: Automatic computation of derivatives using calculus rules
- **Expression Evaluation**: Numerical evaluation of expressions at specific points
- **Expression Simplification**: Basic algebraic simplification
- **Expression Representation**: Human-readable string representation

### 📐 **Supported Functions**
- **Polynomials**: Constants, variables, powers, addition, multiplication
- **Trigonometric**: sin(x), cos(x) with chain rule support
- **Logarithmic**: ln(x) with chain rule support
- **Composite Functions**: Automatic chain rule application

### 🔬 **Mathematical Rules Implemented**
- **Product Rule**: (f·g)' = f'·g + f·g'
- **Chain Rule**: (f(g(x)))' = f'(g(x))·g'(x)
- **Power Rule**: (x^n)' = n·x^(n-1)
- **Trigonometric Rules**: sin'(x) = cos(x), cos'(x) = -sin(x)
- **Logarithmic Rules**: ln'(x) = 1/x

## Project Structure

```
├── CMakeLists.txt          # Build configuration
├── README.md              # This file
├── include/               # Header files
│   ├── core/
│   │   └── Expression.h   # Core expression classes
│   └── examples/
│       ├── BasicDerivative.h
│       └── ProductRule.h
└── src/                   # Source files
    ├── main.cpp           # Main program
    ├── core/
    │   └── Expression.cpp # Core implementation
    └── examples/
        ├── BasicDerivative.cpp
        └── ProductRule.cpp
```

## Building and Running

### Prerequisites
- C++17 compatible compiler (GCC 7+, Clang 5+, MSVC 2017+)
- CMake 3.16 or higher

### Build Instructions

```bash
# Create build directory
mkdir build && cd build

# Configure with CMake
cmake ..

# Build the project
make

# Run the program
./math_examples
```

## Usage Examples

### Basic Expression Creation

```cpp
#include "core/Expression.h"
using namespace MathLib;

// Create variables and constants
auto x = variable();
auto c = constant(5.0);

// Build expressions
auto polynomial = add(
    multiply(constant(3), power(x, constant(2))),  // 3x^2
    multiply(constant(2), x)                       // + 2x
);

// Evaluate at x = 2
double result = polynomial->evaluate(2.0);  // Result: 16

// Get derivative
auto derivative = polynomial->derivative();
std::cout << derivative->toString();  // Output: ((3 * (2 * x)) + 2)
```

### Advanced Examples

```cpp
// Trigonometric function: sin(x^2)
auto trig_expr = sin(power(variable(), constant(2)));

// Product of functions: x * ln(x)
auto product_expr = multiply(variable(), ln(variable()));

// Complex composition: sin(x^2) * ln(x)
auto complex_expr = multiply(
    sin(power(variable(), constant(2))),
    ln(variable())
);

// All support automatic differentiation
auto derivative = complex_expr->derivative()->simplify();
```

## Interactive Features

The program includes several interactive modes:

1. **Basic Derivative Examples**: Demonstrates derivatives of common functions
2. **Product Rule Examples**: Shows step-by-step product rule applications
3. **Interactive Expression Builder**: Build and test custom expressions
4. **Comprehensive Test Suite**: Run all examples with numerical verification

## Mathematical Accuracy

The library includes numerical verification of analytical derivatives using finite differences:

```cpp
// Analytical derivative
double analytical = derivative->evaluate(x_point);

// Numerical verification (central difference)
double numerical = (f(x + h) - f(x - h)) / (2*h);

// Compare results
double error = abs(analytical - numerical);
```

## Extension Ideas

### 🚀 **Potential Enhancements**

1. **Additional Functions**
   - Exponential functions (e^x)
   - Inverse trigonometric functions (arcsin, arccos, arctan)
   - Hyperbolic functions (sinh, cosh, tanh)
   - More logarithmic bases (log₁₀, log₂)

2. **Advanced Calculus**
   - **Integration**: Symbolic and numerical integration
   - **Partial Derivatives**: Multi-variable calculus
   - **Taylor Series**: Polynomial approximations
   - **Limits**: Symbolic limit computation

3. **Linear Algebra**
   - **Matrix Operations**: Addition, multiplication, determinants
   - **Vector Calculus**: Gradients, divergence, curl
   - **Eigenvalue Problems**: Characteristic polynomials

4. **Numerical Methods**
   - **Root Finding**: Newton-Raphson, bisection method
   - **Optimization**: Gradient descent, Newton's method
   - **Differential Equations**: Euler's method, Runge-Kutta

5. **Complex Analysis**
   - **Complex Numbers**: Operations in ℂ
   - **Complex Functions**: Analytic functions, residues
   - **Fourier Analysis**: DFT, FFT implementations

6. **Statistical Functions**
   - **Probability Distributions**: Normal, binomial, Poisson
   - **Regression Analysis**: Linear, polynomial, non-linear
   - **Hypothesis Testing**: t-tests, chi-square tests

7. **Computational Improvements**
   - **Expression Parsing**: String-to-expression conversion
   - **Better Simplification**: More sophisticated algebraic rules
   - **Performance Optimization**: Expression caching, lazy evaluation
   - **Parallel Computation**: Multi-threaded evaluation

8. **Visualization**
   - **Function Plotting**: 2D and 3D graphing capabilities
   - **Animation**: Dynamic visualization of mathematical concepts
   - **Interactive GUI**: User-friendly interface

## Contributing

This project is open to contributions! Some areas where help would be appreciated:

- Adding new mathematical functions
- Improving expression simplification algorithms
- Implementing numerical methods
- Adding comprehensive test suites
- Performance optimizations
- Documentation improvements

## License

This project is open source. Feel free to use, modify, and distribute according to your needs.

---

**Happy Computing! 🧮✨**

*"Mathematics is the language with which God has written the universe."* - Galileo Galilei
