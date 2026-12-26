#ifndef SCANNER_H
#define SCANNER_H 1

#include <string>
#include <iostream>
#include <vector>

enum {
    NUMBER,
    PLUS,
    MINUS,
    MUL,
    DIV,
    MOD,
    POW,
    NEG,
    LPAR,
    RPAR,
    X,
    Y,
    NAME,
    CM,
    ENDL,
    ILLEGAL
};

class Token {
public:
    int token;
    double double_value;
    std::string string_value;

    Token(
        int t = ILLEGAL, 
        double v = 0., 
        const std::string& s = std::string()
    ):
        token(t),
        double_value(v),
        string_value(s)
    {}
};

class Scanner {
private:
    std::string txt;
public:
    std::vector<Token> tokens;

    Scanner():
        txt(""),
        tokens()
    {}
    
    void setText(const std::string& s) {
        txt = s;
    }
    
    void parse();
};

std::ostream& operator<<(std::ostream& s, const Token& t);

#endif

