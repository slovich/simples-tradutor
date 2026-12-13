#ifndef SCANNER_H
#define SCANNER_H

#include "Token.h"

#include <cstddef>
#include <string>

class Scanner {
private:
    std::string entrada;
    std::size_t posicao;

    char caractereAtual() const;
    void avancar();
    void ignorarEspacos();

    static bool ehDigito(char caractere);
    static bool ehLetraMinuscula(char caractere);
    static bool ehLetra(char caractere);
    static bool ehCaractereIdentificador(char caractere);

public:
    explicit Scanner(const std::string& texto);

    Token nextToken();
};

#endif
