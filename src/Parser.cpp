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

void Parser::programa() {
    if (tokenAtual.tipo != TokenType::LET &&
        tokenAtual.tipo != TokenType::PRINT) {
        throw std::runtime_error(
            "Erro sintatico: instrucao 'let' ou 'print' esperada na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    while (tokenAtual.tipo == TokenType::LET ||
           tokenAtual.tipo == TokenType::PRINT) {
        instrucao();
    }

    if (tokenAtual.tipo != TokenType::END_OF_FILE) {
        throw std::runtime_error(
            "Erro sintatico: token inesperado na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }
}

void Parser::instrucao() {
    if (tokenAtual.tipo == TokenType::LET) {
        instrucaoLet();
        return;
    }

    if (tokenAtual.tipo == TokenType::PRINT) {
        instrucaoPrint();
        return;
    }

    throw std::runtime_error(
        "Erro sintatico: instrucao 'let' ou 'print' esperada na posicao " +
        std::to_string(tokenAtual.posicao) + "."
    );
}

void Parser::instrucaoLet() {
    match(TokenType::LET);

    if (tokenAtual.tipo != TokenType::IDENT) {
        throw std::runtime_error(
            "Erro sintatico: identificador esperado na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    const std::string identificadorDestino = tokenAtual.lexema;
    match(TokenType::IDENT);
    match(TokenType::EQ);

    expressao();

    comandos.push_back("pop " + identificadorDestino);

    match(TokenType::SEMICOLON);
}

void Parser::instrucaoPrint() {
    match(TokenType::PRINT);

    expressao();

    comandos.push_back("print");

    match(TokenType::SEMICOLON);
}

void Parser::termo() {
    if (tokenAtual.tipo == TokenType::NUMBER) {
        comandos.push_back("push " + tokenAtual.lexema);
        match(TokenType::NUMBER);
        return;
    }

    if (tokenAtual.tipo == TokenType::IDENT) {
        comandos.push_back("push " + tokenAtual.lexema);
        match(TokenType::IDENT);
        return;
    }

    throw std::runtime_error(
        "Erro sintatico: numero ou identificador esperado na posicao " +
        std::to_string(tokenAtual.posicao) + "."
    );
}

void Parser::operacao() {
    while (tokenAtual.tipo == TokenType::PLUS ||
           tokenAtual.tipo == TokenType::MINUS) {
        const TokenType operador = tokenAtual.tipo;
        match(operador);

        termo();

        if (operador == TokenType::PLUS) {
            comandos.push_back("add");
        } else {
            comandos.push_back("sub");
        }
    }
}

void Parser::expressao() {
    termo();
    operacao();
}

std::vector<std::string> Parser::parse() {
    comandos.clear();

    try {
        programa();
    } catch (...) {
        comandos.clear();
        throw;
    }

    return comandos;
}
