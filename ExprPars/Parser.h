#ifndef PARSER_H
#define PARSER_H

#include <vector>
#include <deque>
#include <stdexcept>
#include "Scanner.h"

class Parser {
public:
    Scanner scanner;
    std::vector<Token> rpn;
    mutable std::deque<double> stack;
    
    Parser():
        scanner(),
        rpn()
    {}
    
    void setText(const char *txt);
    void setText(const std::string& str) {
        setText(str.c_str());
    }
    
    bool parse();
    double evaluate(double x = 0., double y = 0.) const;
private:
    std::size_t curpos;     // Position in lexeme stream
    int peekToken() const;
    void skipToken(int lexType = (-1));
    // S -> F ENDL
    // F -> T Ftail
    // Ftail -> eps | PLUS T Ftail | MINUS T Ftail
    // T -> M Ttail
    // Ttail -> eps | MUL M Ttail | DIV M Ttail | 
    //          MOD M Ttail 
    // M -> PLUS M | MINUS M | B E
    // B -> NUMBER | Func | X | Y | LPAR F RPAR
    // E -> eps | M
    // Func -> NAME LPAR L RPAR
    // L -> F Ltail
    // Ltail -> eps | CM F Ltail

    void processS();
    void processF();
    void processFtail();
    void processT();
    void processTtail();
    void processM();
    void processB();
    void processE();
    void processFunc();
    void processL();
    void processLtail();
};     
    
#endif    
