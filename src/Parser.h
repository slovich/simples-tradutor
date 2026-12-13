#ifndef PARSER_H
#define PARSER_H

#include "Scanner.h"
#include "Token.h"

#include <string>
#include <vector>

class Parser {
private:
    Scanner scanner;
    Token tokenAtual;
    std::vector<std::string> comandos;

    void avancar();
    void match(TokenType esperado);
    void programa();
    void instrucao();
    void instrucaoLet();
    void instrucaoPrint();
    void expressao();
    void operacao();
    void termo();

public:
    explicit Parser(const std::string& entrada);

    std::vector<std::string> parse();
};

#endif
