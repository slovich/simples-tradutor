#ifndef PARSER_H
#define PARSER_H

#include "Command.h"
#include "Scanner.h"
#include "Token.h"

#include <string>
#include <vector>

class Parser {
private:
    Scanner scanner;
    Token tokenAtual;
    std::vector<Command> comandos;

    void avancar();
    void match(TokenType esperado);
    void programa();
    void instrucao();
    void instrucaoLet();
    void instrucaoPrint();
    void expressao();
    void termo();
    void fator();

public:
    explicit Parser(const std::string& entrada);
    std::vector<Command> parse();
};

#endif
