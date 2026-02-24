#define _USE_MATH_DEFINES

#include "mathparser.h"
#include <cctype>
#include <sstream>
#include <algorithm>
#include <cmath>
#include <limits>

// Определение констант если их нет
#ifndef M_PI
    #define M_PI 3.14159265358979323846
#endif
#ifndef M_E
    #define M_E 2.71828182845904523536
#endif


MathParser::MathParser() {
    // Инициализация
}

double MathParser::evaluate(const std::string& expression, double x, double y, double z) {
    try {
        variables["x"] = x;
        variables["y"] = y;
        variables["z"] = z;
        variables["pi"] = M_PI;
        variables["e"] = M_E;
        
        auto tokens = tokenize(expression);
        if (tokens.empty()) {
            throw std::runtime_error("Empty expression");
        }
        
        auto rpn = toRPN(tokens);
        return evaluateRPN(rpn);
    } catch (const std::exception& e) {
        errorMessage = e.what();
        return std::numeric_limits<double>::quiet_NaN();
    }
}

bool MathParser::isValid(const std::string& expression) {
    try {
        auto tokens = tokenize(expression);
        auto rpn = toRPN(tokens);
        return true;
    } catch (...) {
        return false;
    }
}

std::vector<MathParser::Token> MathParser::tokenize(const std::string& expression) {
    std::vector<Token> tokens;
    size_t i = 0;
    
    while (i < expression.length()) {
        // Пропуск пробелов
        if (std::isspace(static_cast<unsigned char>(expression[i]))) {
            i++;
            continue;
        }
        
        // Числа
        if (std::isdigit(static_cast<unsigned char>(expression[i])) || expression[i] == '.') {
            std::string num;
            while (i < expression.length() && 
                   (std::isdigit(static_cast<unsigned char>(expression[i])) || expression[i] == '.')) {
                num += expression[i++];
            }
            Token token;
            token.type = Token::NUMBER;
            token.number = std::stod(num);
            token.value = num;
            tokens.push_back(token);
            continue;
        }
        
        // Переменные и функции
        if (std::isalpha(static_cast<unsigned char>(expression[i]))) {
            std::string name;
            while (i < expression.length() && 
                   (std::isalnum(static_cast<unsigned char>(expression[i])) || expression[i] == '_')) {
                name += expression[i++];
            }
            
            // Проверка на функцию
            std::vector<std::string> functions = {
                "sin", "cos", "tan", "asin", "acos", "atan",
                "sinh", "cosh", "tanh", "exp", "log", "log10",
                "sqrt", "abs", "ceil", "floor"
            };
            
            if (std::find(functions.begin(), functions.end(), name) != functions.end()) {
                Token token;
                token.type = Token::FUNCTION;
                token.value = name;
                tokens.push_back(token);
            } else {
                Token token;
                token.type = Token::VARIABLE;
                token.value = name;
                tokens.push_back(token);
            }
            continue;
        }
        
        // Операторы и скобки
        char c = expression[i];
        if (c == '+' || c == '-' || c == '*' || c == '/' || c == '^') {
            Token token;
            token.type = Token::OPERATOR;
            token.value = std::string(1, c);
            tokens.push_back(token);
            i++;
        } else if (c == '(') {
            Token token;
            token.type = Token::LEFT_PAREN;
            token.value = "(";
            tokens.push_back(token);
            i++;
        } else if (c == ')') {
            Token token;
            token.type = Token::RIGHT_PAREN;
            token.value = ")";
            tokens.push_back(token);
            i++;
        } else {
            throw std::runtime_error("Unknown character: " + std::string(1, c));
        }
    }
    
    return tokens;
}

std::vector<MathParser::Token> MathParser::toRPN(const std::vector<Token>& tokens) {
    std::vector<Token> output;
    std::stack<Token> operators;
    
    for (size_t i = 0; i < tokens.size(); i++) {
        const Token& token = tokens[i];
        
        if (token.type == Token::NUMBER) {
            output.push_back(token);
        } else if (token.type == Token::VARIABLE) {
            output.push_back(token);
        } else if (token.type == Token::FUNCTION) {
            operators.push(token);
        } else if (token.type == Token::OPERATOR) {
            while (!operators.empty() && 
                   operators.top().type == Token::OPERATOR &&
                   ((getPrecedence(operators.top().value) > getPrecedence(token.value)) ||
                    (getPrecedence(operators.top().value) == getPrecedence(token.value) && 
                     !isRightAssociative(token.value)))) {
                output.push_back(operators.top());
                operators.pop();
            }
            operators.push(token);
        } else if (token.type == Token::LEFT_PAREN) {
            operators.push(token);
        } else if (token.type == Token::RIGHT_PAREN) {
            while (!operators.empty() && operators.top().type != Token::LEFT_PAREN) {
                output.push_back(operators.top());
                operators.pop();
            }
            if (operators.empty()) {
                throw std::runtime_error("Mismatched parentheses");
            }
            operators.pop(); // Убрать '('
            
            if (!operators.empty() && operators.top().type == Token::FUNCTION) {
                output.push_back(operators.top());
                operators.pop();
            }
        }
    }
    
    while (!operators.empty()) {
        if (operators.top().type == Token::LEFT_PAREN) {
            throw std::runtime_error("Mismatched parentheses");
        }
        output.push_back(operators.top());
        operators.pop();
    }
    
    return output;
}

double MathParser::evaluateRPN(const std::vector<Token>& rpn) {
    std::stack<double> stack;
    
    for (const Token& token : rpn) {
        if (token.type == Token::NUMBER) {
            stack.push(token.number);
        } else if (token.type == Token::VARIABLE) {
            if (variables.find(token.value) != variables.end()) {
                stack.push(variables[token.value]);
            } else {
                throw std::runtime_error("Unknown variable: " + token.value);
            }
        } else if (token.type == Token::OPERATOR) {
            if (stack.size() < 2) {
                throw std::runtime_error("Invalid expression");
            }
            double b = stack.top(); stack.pop();
            double a = stack.top(); stack.pop();
            stack.push(applyOperator(token.value, a, b));
        } else if (token.type == Token::FUNCTION) {
            if (stack.empty()) {
                throw std::runtime_error("Invalid expression");
            }
            double arg = stack.top(); stack.pop();
            stack.push(applyFunction(token.value, arg));
        }
    }
    
    if (stack.size() != 1) {
        throw std::runtime_error("Invalid expression");
    }
    
    return stack.top();
}

int MathParser::getPrecedence(const std::string& op) {
    if (op == "+" || op == "-") return 1;
    if (op == "*" || op == "/") return 2;
    if (op == "^") return 3;
    return 0;
}

bool MathParser::isRightAssociative(const std::string& op) {
    return op == "^";
}

double MathParser::applyOperator(const std::string& op, double a, double b) {
    if (op == "+") return a + b;
    if (op == "-") return a - b;
    if (op == "*") return a * b;
    if (op == "/") {
        if (b == 0) throw std::runtime_error("Division by zero");
        return a / b;
    }
    if (op == "^") return std::pow(a, b);
    throw std::runtime_error("Unknown operator: " + op);
}

double MathParser::applyFunction(const std::string& func, double arg) {
    if (func == "sin") return std::sin(arg);
    if (func == "cos") return std::cos(arg);
    if (func == "tan") return std::tan(arg);
    if (func == "asin") return std::asin(arg);
    if (func == "acos") return std::acos(arg);
    if (func == "atan") return std::atan(arg);
    if (func == "sinh") return std::sinh(arg);
    if (func == "cosh") return std::cosh(arg);
    if (func == "tanh") return std::tanh(arg);
    if (func == "exp") return std::exp(arg);
    if (func == "log") return std::log(arg);
    if (func == "log10") return std::log10(arg);
    if (func == "sqrt") return std::sqrt(arg);
    if (func == "abs") return std::abs(arg);
    if (func == "ceil") return std::ceil(arg);
    if (func == "floor") return std::floor(arg);
    throw std::runtime_error("Unknown function: " + func);
}
