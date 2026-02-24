#ifndef MATHPARSER_H
#define MATHPARSER_H

#include <string>
#include <vector>
#include <map>
#include <stack>
#include <memory>
#include <cmath>
#include <stdexcept>

class MathParser {
public:
    MathParser();
    
    // Парсинг и вычисление выражения
    double evaluate(const std::string& expression, double x, double y = 0, double z = 0);
    
    // Проверка корректности выражения
    bool isValid(const std::string& expression);
    
    // Получение сообщения об ошибке
    std::string getError() const { return errorMessage; }
    
private:
    std::string errorMessage;
    std::map<std::string, double> variables;
    
    // Токенизация
    struct Token {
        enum Type { NUMBER, VARIABLE, OPERATOR, FUNCTION, LEFT_PAREN, RIGHT_PAREN };
        Type type;
        std::string value;
        double number;
    };
    
    std::vector<Token> tokenize(const std::string& expression);
    std::vector<Token> toRPN(const std::vector<Token>& tokens);
    double evaluateRPN(const std::vector<Token>& rpn);
    
    int getPrecedence(const std::string& op);
    bool isRightAssociative(const std::string& op);
    double applyOperator(const std::string& op, double a, double b);
    double applyFunction(const std::string& func, double arg);
};

#endif // MATHPARSER_H
