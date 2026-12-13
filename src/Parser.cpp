#include "Parser.h"

#include <stdexcept>

Parser::Parser(const std::string& entrada)
    : scanner(entrada),
      tokenAtual(scanner.nextToken()) {
}

void Parser::avancar() {
    tokenAtual = scanner.nextToken();
}

void Parser::match(TokenType esperado) {
    if (tokenAtual.tipo != esperado) {
        throw std::runtime_error(
            "Erro sintatico: token inesperado na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    avancar();
}

void Parser::numero() {
    if (tokenAtual.tipo != TokenType::NUMBER) {
        throw std::runtime_error(
            "Erro sintatico: numero esperado na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    comandos.push_back("push " + tokenAtual.lexema);
    match(TokenType::NUMBER);
}

void Parser::operacao() {
    while (tokenAtual.tipo == TokenType::PLUS ||
           tokenAtual.tipo == TokenType::MINUS) {
        const TokenType operador = tokenAtual.tipo;
        match(operador);

        numero();

        if (operador == TokenType::PLUS) {
            comandos.push_back("add");
        } else {
            comandos.push_back("sub");
        }
    }
}

void Parser::expressaoAritmetica() {
    numero();
    operacao();
}

std::vector<std::string> Parser::parse() {
    comandos.clear();

    expressaoAritmetica();

    if (tokenAtual.tipo != TokenType::END_OF_FILE) {
        throw std::runtime_error(
            "Erro sintatico: token inesperado na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    return comandos;
}
