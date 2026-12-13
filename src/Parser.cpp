#include "Parser.h"

#include <stdexcept>
#include <utility>

Parser::Parser(const std::string& entrada)
    : scanner(entrada), tokenAtual(scanner.nextToken()) {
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
    if (tokenAtual.tipo != TokenType::LET && tokenAtual.tipo != TokenType::PRINT) {
        throw std::runtime_error(
            "Erro sintatico: instrucao 'let' ou 'print' esperada na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    while (tokenAtual.tipo == TokenType::LET || tokenAtual.tipo == TokenType::PRINT) {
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
    } else if (tokenAtual.tipo == TokenType::PRINT) {
        instrucaoPrint();
    } else {
        throw std::runtime_error(
            "Erro sintatico: instrucao 'let' ou 'print' esperada na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }
}

void Parser::instrucaoLet() {
    match(TokenType::LET);
    if (tokenAtual.tipo != TokenType::IDENT) {
        throw std::runtime_error(
            "Erro sintatico: identificador esperado na posicao " +
            std::to_string(tokenAtual.posicao) + "."
        );
    }

    const std::string destino = tokenAtual.lexema;
    match(TokenType::IDENT);
    match(TokenType::EQ);
    expressao();
    comandos.emplace_back(CommandType::POP, destino);
    match(TokenType::SEMICOLON);
}

void Parser::instrucaoPrint() {
    match(TokenType::PRINT);
    expressao();
    comandos.emplace_back(CommandType::PRINT);
    match(TokenType::SEMICOLON);
}

void Parser::fator() {
    if (tokenAtual.tipo == TokenType::NUMBER) {
        comandos.emplace_back(CommandType::PUSH_LITERAL, tokenAtual.lexema);
        match(TokenType::NUMBER);
        return;
    }

    if (tokenAtual.tipo == TokenType::IDENT) {
        comandos.emplace_back(CommandType::PUSH_VARIABLE, tokenAtual.lexema);
        match(TokenType::IDENT);
        return;
    }

    throw std::runtime_error(
        "Erro sintatico: numero ou identificador esperado na posicao " +
        std::to_string(tokenAtual.posicao) + "."
    );
}

void Parser::termo() {
    fator();
    while (tokenAtual.tipo == TokenType::MULTIPLY || tokenAtual.tipo == TokenType::DIVIDE) {
        const TokenType operador = tokenAtual.tipo;
        match(operador);
        fator();
        comandos.emplace_back(
            operador == TokenType::MULTIPLY ? CommandType::MUL : CommandType::DIV
        );
    }
}

void Parser::expressao() {
    termo();
    while (tokenAtual.tipo == TokenType::PLUS || tokenAtual.tipo == TokenType::MINUS) {
        const TokenType operador = tokenAtual.tipo;
        match(operador);
        termo();
        comandos.emplace_back(
            operador == TokenType::PLUS ? CommandType::ADD : CommandType::SUB
        );
    }
}

std::vector<Command> Parser::parse() {
    comandos.clear();
    try {
        programa();
    } catch (...) {
        comandos.clear();
        throw;
    }
    return comandos;
}
