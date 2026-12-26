#include <ostream>
#include <stdexcept>
#include <map>
#include <cmath>
#include "Parser.h"

// Table of standard functions
class StdFunc {
public:
    // const char* funcName;
    int numArgs;
    double (*func1)(double x);
    double (*func2)(double x, double y);

    StdFunc(
        // const char* name = nullptr, 
        int num_args = 0,
        double (*f1)(double x) = nullptr,
        double (*f2)(double x, double y) = nullptr
    ):
        // funcName(name),
        numArgs(num_args),
        func1(f1),
        func2(f2)
    {}
};

const std::map<const std::string, const StdFunc>
    stdFunctions = {
    { "sin", { 1, sin } },
    { "cos", { 1, cos } }, 
    { "exp", { 1, exp } }, 
    { "log", { 1, log } }, 
    { "ln", { 1, log } }, 
    { "sqrt", { 1, sqrt } }, 
    { "atan", { 1, atan } }, 
    { "arctg", { 1, atan } }, 
    { "atan2", { 2, nullptr, atan2 } }, 
    { "pow", { 2, nullptr, pow } } 
};
    
void Parser::setText(const char *txt) {
    scanner.setText(txt);
    scanner.parse();
    rpn.clear();
    curpos = 0;
}

bool Parser::parse() {
    curpos = 0;
    try {
        processS();
        return true;
    } catch (const std::logic_error& e) {
        std::cerr << e.what() << std::endl;
        return false;
    }
}

int Parser::peekToken() const {
    if (curpos >= scanner.tokens.size())
        return ENDL;
    return scanner.tokens[curpos].token;
}

void Parser::skipToken(int lexType) {
    if (curpos >= scanner.tokens.size())
        throw std::logic_error("Unexpected end of formula");
    if (lexType < 0) {
        ++curpos;
    } else {
        if (scanner.tokens[curpos].token != lexType) {
            throw std::logic_error(
                "Syntax: illegal lexeme"
            );
        }
        ++curpos;
    }
}    

void Parser::processS() {
    processF();
    skipToken(ENDL);
}

void Parser::processF() {
    processT();
    processFtail();
}

void Parser::processFtail() {
    int token = peekToken();
    if (token == PLUS) {
        skipToken(PLUS);
        processT();
        rpn.push_back(Token(PLUS));
        processFtail();
    } else if (token == MINUS) {
        skipToken(MINUS);
        processT();
        rpn.push_back(Token(MINUS));
        processFtail();
    } else {
        // Nothing to do...
    }
}

void Parser::processT() {
    processM();
    processTtail();
}

void Parser::processTtail() {
    int token = peekToken();
    if (token == MUL) {
        skipToken(MUL);
        processM();
        rpn.push_back(Token(MUL));
        processTtail();
    } else if (token == DIV) {
        skipToken(DIV);
        processM();
        rpn.push_back(Token(DIV));
        processTtail();
    } else if (token == MOD) {
        skipToken(MOD);
        processM();
        rpn.push_back(Token(MOD));
        processTtail();
    } else {
        // Nothing to do...
    }
}

void Parser::processM() {
    int token = peekToken();
    if (token == PLUS) {
        skipToken(PLUS);
        processM();
    } else if (token == MINUS) {
        skipToken(MINUS);
        processM();
        rpn.push_back(Token(NEG));
    } else {
        processB();
        processE();     
    }
}    

void Parser::processB() {
    int token = peekToken();
    if (token == NUMBER) {
        rpn.push_back(scanner.tokens[curpos]);
        skipToken(NUMBER);
    } else if (token == NAME) {
        processFunc();
    } else if (token == X) {
        rpn.push_back(scanner.tokens[curpos]);
        skipToken(X);
    } else if (token == Y) {
        rpn.push_back(scanner.tokens[curpos]);
        skipToken(Y);
    } else if (token == LPAR) {
        skipToken(LPAR);
        processF();
        skipToken(RPAR);
    } else {
        throw std::logic_error(
            "Syntax: incorrect multiplier"
        );
    } 
}

void Parser::processE() {
    int token = peekToken();
    if (token == POW) {
        skipToken(POW);
        processM();
        rpn.push_back(POW);
    } else {
        // Empty     
    }
}    
    
void Parser::processFunc() {
    int token = peekToken();
    if (token != NAME) {
        throw std::logic_error(
            "Syntax: incorrect function"
        );
    }
    Token funcName = scanner.tokens[curpos];
    skipToken(NAME);
    skipToken(LPAR);
    processL();
    skipToken(RPAR);
    rpn.push_back(funcName);
}

void Parser::processL() {
    processF();
    processLtail();
}

void Parser::processLtail() {
    int token = peekToken();
    if (token == CM) {
        skipToken(CM);
        processF();
        processLtail();
    } else {
        if (peekToken() != RPAR) {
            throw std::logic_error(
                "Syntax: no closing )"
            );
        }    
    }     
}

double Parser::evaluate(double x, double y) const {
    stack.clear();
    for (const auto& token: rpn) {
        if (token.token == NUMBER) {
            stack.push_back(token.double_value);
        } else if (token.token == PLUS) {
            if (stack.size() < 2)
                throw std::range_error(
                    "Stack underflow"
                );
            double yy = stack.back(); stack.pop_back();
            double xx = stack.back(); stack.pop_back();
            stack.push_back(xx + yy);
        } else if (token.token == MINUS) {
            if (stack.size() < 2)
                throw std::range_error(
                    "Stack underflow"
                );
            double yy = stack.back(); stack.pop_back();
            double xx = stack.back(); stack.pop_back();
            stack.push_back(xx - yy);
        } else if (token.token == MUL) {
            if (stack.size() < 2)
                throw std::range_error(
                    "Stack underflow"
                );
            double yy = stack.back(); stack.pop_back();
            double xx = stack.back(); stack.pop_back();
            stack.push_back(xx * yy);
        } else if (token.token == DIV) {
            if (stack.size() < 2)
                throw std::range_error(
                    "Stack underflow"
                );
            double yy = stack.back(); stack.pop_back();
            double xx = stack.back(); stack.pop_back();
            stack.push_back(xx / yy);
        } else if (token.token == MOD) {
            if (stack.size() < 2)
                throw std::range_error(
                    "Stack underflow"
                );
            double yy = stack.back(); stack.pop_back();
            double xx = stack.back(); stack.pop_back();
            stack.push_back(fmod(xx, yy));
        } else if (token.token == NEG) {
            if (stack.size() < 1)
                throw std::range_error(
                    "Stack underflow"
                );
            double xx = stack.back(); stack.pop_back();
            stack.push_back(-xx);
        } else if (token.token == POW) {
            if (stack.size() < 2)
                throw std::range_error(
                    "Stack underflow"
                );
            double yy = stack.back(); stack.pop_back();
            double xx = stack.back(); stack.pop_back();
            stack.push_back(pow(xx, yy));
        } else if (token.token == X) {
            stack.push_back(x);
        } else if (token.token == Y) {
            stack.push_back(y);
        } else if (token.token == NAME) {
            if (stdFunctions.count(
                    token.string_value
                ) > 0
            ) {
                /*
                const StdFunc& f = stdFunctions[
                    token.string_value.c_str()
                ];
                */
                const StdFunc& f = stdFunctions.find(
                    token.string_value
                )->second;
                std::size_t n = f.numArgs;
                if (stack.size() < n)
                    throw std::range_error(
                        "Stack underflow"
                    );
                if (n == 1) {
                    double x = stack.back();
                    stack.pop_back();
                    double res = (*f.func1)(x);
                    stack.push_back(res);
                } else if (n == 2) {
                    double y = stack.back();
                    stack.pop_back();
                    double x = stack.back();
                    stack.pop_back();
                    double res = (*f.func2)(x, y);
                    stack.push_back(res);
                }    
             } else {
                std::cerr << "Unknown function: "
                          << token.string_value
                          << std::endl;
                if (stack.size() < 1)
                    throw std::range_error(
                        "Stack underflow"
                    );
                stack.pop_back();
                stack.push_back(0.);
             }             
        }
    } // end while
    return stack.back();
}
        
#ifdef PARSER_TEST 

int main() {
    while (true) {
        std::string formula;
        std::getline(std::cin, formula);
        if (
            !std::cin || formula == "" ||
            formula == "q"
        )
            break;
        Parser parser;
        parser.setText(formula);
        if (!parser.parse()) {
            std::cout << "Syntax error" << std::endl;
        } else {
            for (const Token& token: parser.rpn) {
                std::cout << " " << token;
            }
            std::cout << std::endl;
        
            try {
                double res = parser.evaluate(10., 20.);
                std::cout << "= " << res << std::endl;
            } catch (const std::range_error& e) {
                std::cerr << e.what() << std::endl;
            } 
        }
    } // end while
    return 0;
}

#endif

