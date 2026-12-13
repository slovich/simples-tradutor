#ifndef TOKEN_H
#define TOKEN_H

#include <cstddef>
#include <string>

enum class TokenType {
    NUMBER,
    IDENT,
    LET,
    PRINT,
    PLUS,
    MINUS,
    MULTIPLY,
    DIVIDE,
    EQ,
    SEMICOLON,
    END_OF_FILE
};

struct Token {
    TokenType tipo;
    std::string lexema;
    std::size_t posicao;

    Token(TokenType tipoToken, const std::string& lexemaToken, std::size_t posicaoToken)
        : tipo(tipoToken), lexema(lexemaToken), posicao(posicaoToken) {
    }
};

#endif
