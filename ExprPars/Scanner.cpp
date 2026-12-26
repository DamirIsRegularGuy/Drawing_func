#include <cmath>
#include "Scanner.h"

void Scanner::parse() {
    std::size_t n = txt.size();
    tokens.clear();
    std::size_t i = 0;
    while (i < n) {
        if (txt[i] == '+') {
            tokens.push_back(Token(PLUS));
            ++i;
        } else if (txt[i] == '-') {
            tokens.push_back(Token(MINUS));
            ++i;
        } else if (txt[i] == '*') {
            tokens.push_back(Token(MUL));
            ++i;
        } else if (txt[i] == '/') {
            tokens.push_back(Token(DIV));
            ++i;
        } else if (txt[i] == '%') {
            tokens.push_back(Token(MOD));
            ++i;
        } else if (txt[i] == '^') {
            tokens.push_back(Token(POW));
            ++i;
        } else if (txt[i] == '(') {
            tokens.push_back(Token(LPAR));
            ++i;
        } else if (txt[i] == ')') {
            tokens.push_back(Token(RPAR));
            ++i;
        } else if (txt[i] == ',') {
            tokens.push_back(Token(CM));
            ++i;
        } else if (txt[i] == 'x' || txt[i] == 'X') {
            tokens.push_back(Token(X));
            ++i;
        } else if (txt[i] == 'y' || txt[i] == 'Y') {
            tokens.push_back(Token(Y));
            ++i;
        } else if (std::isdigit(txt[i])) {
            std::size_t lenNumber;
            double v = 
                std::stod(txt.c_str() + i, &lenNumber);
            tokens.push_back(Token(NUMBER, v));
            i += lenNumber;
        } else if (std::isalpha(txt[i])) {
            Token t(NAME);
            while (
                i < n && 
                (std::isalnum(txt[i]) ||
                txt[i] == '_')
            ) {
                t.string_value += txt[i];
                ++i;
            }
            if (t.string_value == "pi") {
                tokens.push_back(
                    Token(NUMBER, M_PI)
                );
            } else if (t.string_value == "e") {
                tokens.push_back(
                    Token(NUMBER, M_E)
                );    
            } else {            
                tokens.push_back(t);
            }
        } else if (std::isspace(txt[i])) {
            ++i;    
        } else {
            tokens.push_back(
                Token(ILLEGAL)
            );
            ++i;
        }    
     } // end while
     tokens.push_back(Token(ENDL));
}

std::ostream& operator<<(std::ostream& s, const Token& t) {
    switch(t.token) {
    case NUMBER:
        s << "(NUMBER " << t.double_value << ")";    
        break;
    case PLUS:
        s << "PLUS";    
        break;
    case MINUS:
        s << "MINUS";    
        break;
    case MUL:
        s << "MUL";    
        break;
    case DIV:
        s << "DIV";    
        break;
    case MOD:
        s << "MOD";    
        break;
    case POW:
        s << "POW";    
        break;
    case NEG:
        s << "NEG";
        break;
    case LPAR:
        s << "LPAR";    
        break;
    case RPAR:
        s << "RPAR";    
        break;
    case CM:
        s << "CM";    
        break;
    case X:
        s << "X";    
        break;
    case Y:
        s << "Y";    
        break;
    case NAME:
        s << "(NAME " << t.string_value << ")";
        break;
    case ENDL:
        s << "ENDL";    
        break;
    case ILLEGAL:
        s << "ILLEGAL";    
        break;
    }
    return s;
}

#ifdef SCANNER_TEST

int main() {
    Scanner scanner;
    std::cout << "Scanner test" << std::endl;
    std::cout << "Input a string:" << std::endl;
    while (true) {
        std::string s;
        std::getline(std::cin, s);
        if (!std::cin || s.size() == 0 || s[0] == 'q')
            break;
        scanner.setText(s);
        scanner.parse();
        for (const auto& t: scanner.tokens) {
            std::cout << t << " ";
        }
        std::cout << std::endl;
    }    
    return 0;        
}        
                        
#endif
                        
