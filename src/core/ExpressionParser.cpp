#include "core/ExpressionParser.h"
#include <cctype>
#include <stdexcept>
#include <sstream>
#include <map>
#include <vector>
#include <algorithm>

namespace MathLib {

namespace {
    // Token types
    enum class TokenType { Number, Variable, Operator, LParen, RParen, Function, End };
    struct Token {
        TokenType type;
        std::string text;
    };

    // Supported functions
    const std::vector<std::string> functions = {"sin", "cos", "ln"};

    // Tokenizer
    class Tokenizer {
        const std::string& input;
        size_t pos;
    public:
        Tokenizer(const std::string& str) : input(str), pos(0) {}
        Token next() {
            while (pos < input.size() && std::isspace(input[pos])) ++pos;
            if (pos >= input.size()) return {TokenType::End, ""};
            char c = input[pos];
            if (std::isdigit(c) || c == '.') {
                size_t start = pos;
                while (pos < input.size() && (std::isdigit(input[pos]) || input[pos] == '.')) ++pos;
                return {TokenType::Number, input.substr(start, pos - start)};
            }
            if (std::isalpha(c)) {
                size_t start = pos;
                while (pos < input.size() && std::isalpha(input[pos])) ++pos;
                std::string name = input.substr(start, pos - start);
                if (std::find(functions.begin(), functions.end(), name) != functions.end())
                    return {TokenType::Function, name};
                return {TokenType::Variable, name};
            }
            if (c == '+') { ++pos; return {TokenType::Operator, "+"}; }
            if (c == '-') { ++pos; return {TokenType::Operator, "-"}; }
            if (c == '*') { ++pos; return {TokenType::Operator, "*"}; }
            if (c == '/') { ++pos; return {TokenType::Operator, "/"}; }
            if (c == '^') { ++pos; return {TokenType::Operator, "^"}; }
            if (c == '(') { ++pos; return {TokenType::LParen, "("}; }
            if (c == ')') { ++pos; return {TokenType::RParen, ")"}; }
            throw std::runtime_error(std::string("Unexpected character: ") + c);
        }
    };

    // Parser (recursive descent)
    class Parser {
        Tokenizer tokenizer;
        Token current;
    public:
        Parser(const std::string& str) : tokenizer(str) { current = tokenizer.next(); }
        ExprPtr parse() { return parseExpression(); }
    private:
        void consume(TokenType type) {
            if (current.type != type) throw std::runtime_error("Unexpected token: " + current.text);
            current = tokenizer.next();
        }
        // Parse lowest precedence: +, -
        ExprPtr parseExpression() {
            ExprPtr node = parseTerm();
            while (current.type == TokenType::Operator && (current.text == "+" || current.text == "-")) {
                std::string op = current.text;
                consume(TokenType::Operator);
                ExprPtr right = parseTerm();
                if (op == "+") node = add(node, right);
                else node = add(node, multiply(constant(-1), right));
            }
            return node;
        }
        // Parse next precedence: *, /
        ExprPtr parseTerm() {
            ExprPtr node = parseFactor();
            while (current.type == TokenType::Operator && (current.text == "*" || current.text == "/")) {
                std::string op = current.text;
                consume(TokenType::Operator);
                ExprPtr right = parseFactor();
                if (op == "*") node = multiply(node, right);
                else node = multiply(node, power(right, constant(-1)));
            }
            return node;
        }
        // Parse next precedence: ^
        ExprPtr parseFactor() {
            ExprPtr node = parsePrimary();
            while (current.type == TokenType::Operator && current.text == "^") {
                consume(TokenType::Operator);
                ExprPtr right = parsePrimary();
                node = power(node, right);
            }
            return node;
        }
        // Parse numbers, variables, functions, parentheses
        ExprPtr parsePrimary() {
            if (current.type == TokenType::Number) {
                double val = std::stod(current.text);
                consume(TokenType::Number);
                return constant(val);
            }
            if (current.type == TokenType::Variable) {
                std::string name = current.text;
                consume(TokenType::Variable);
                // Only support 'x' for now
                if (name != "x") throw std::runtime_error("Only variable 'x' is supported");
                return variable();
            }
            if (current.type == TokenType::Function) {
                std::string func = current.text;
                consume(TokenType::Function);
                consume(TokenType::LParen);
                ExprPtr arg = parseExpression();
                consume(TokenType::RParen);
                if (func == "sin") return sin(arg);
                if (func == "cos") return cos(arg);
                if (func == "ln") return ln(arg);
                throw std::runtime_error("Unknown function: " + func);
            }
            if (current.type == TokenType::LParen) {
                consume(TokenType::LParen);
                ExprPtr node = parseExpression();
                consume(TokenType::RParen);
                return node;
            }
            throw std::runtime_error("Unexpected token: " + current.text);
        }
    };
}

ExprPtr ExpressionParser::parse(const std::string& exprStr) {
    Parser parser(exprStr);
    return parser.parse();
}

} // namespace MathLib
