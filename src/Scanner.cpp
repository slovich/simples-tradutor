#include "Scanner.h"

#include <cctype>
#include <iomanip>
#include <sstream>
#include <stdexcept>

Scanner::Scanner(const std::string& texto)
    : entrada(texto), posicao(0) {
}

char Scanner::caractereAtual() const {
    if (posicao >= entrada.size()) {
        return '\0';
    }

    return entrada[posicao];
}

void Scanner::avancar() {
    if (posicao < entrada.size()) {
        ++posicao;
    }
}

void Scanner::ignorarEspacos() {
    while (posicao < entrada.size()) {
        const char caractere = caractereAtual();

        if (caractere == ' ' || caractere == '\t' ||
            caractere == '\n' || caractere == '\r') {
            avancar();
        } else {
            break;
        }
    }
}

Token Scanner::nextToken() {
    ignorarEspacos();

    const std::size_t posicaoToken = posicao + 1;
    const char caractere = caractereAtual();

    if (posicao >= entrada.size()) {
        return Token(TokenType::END_OF_FILE, "", posicaoToken);
    }

    if (caractere >= '0' && caractere <= '9') {
        const std::size_t inicio = posicao;

        while (caractereAtual() >= '0' && caractereAtual() <= '9') {
            avancar();
        }

        return Token(
            TokenType::NUMBER,
            entrada.substr(inicio, posicao - inicio),
            posicaoToken
        );
    }

    if (caractere == '+') {
        avancar();
        return Token(TokenType::PLUS, "+", posicaoToken);
    }

    if (caractere == '-') {
        avancar();
        return Token(TokenType::MINUS, "-", posicaoToken);
    }

    std::ostringstream mensagem;
    mensagem << "Erro lexico: caractere invalido '";

    if (std::isprint(static_cast<unsigned char>(caractere))) {
        mensagem << caractere;
    } else {
        mensagem << "\\x"
                 << std::uppercase << std::hex << std::setw(2)
                 << std::setfill('0')
                 << static_cast<unsigned int>(
                        static_cast<unsigned char>(caractere)
                    );
    }

    mensagem << "' na posicao " << posicaoToken << '.';
    throw std::runtime_error(mensagem.str());
}
