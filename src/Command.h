#ifndef COMMAND_H
#define COMMAND_H

#include <string>
#include <utility>

// Typed intermediate commands keep numeric literals distinct from variable names.
enum class CommandType {
    PUSH_LITERAL,
    PUSH_VARIABLE,
    POP,
    ADD,
    SUB,
    MUL,
    DIV,
    PRINT
};

struct Command {
    CommandType tipo;
    std::string operando;

    explicit Command(CommandType tipoComando, std::string valor = {})
        : tipo(tipoComando), operando(std::move(valor)) {
    }
};

#endif
