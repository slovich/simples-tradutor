#include "Scanner.h"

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

bool Scanner::ehDigito(char caractere) {
    return caractere >= '0' && caractere <= '9';
}

bool Scanner::ehLetraMinuscula(char caractere) {
    return caractere >= 'a' && caractere <= 'z';
}

bool Scanner::ehLetra(char caractere) {
    return ehLetraMinuscula(caractere) ||
           (caractere >= 'A' && caractere <= 'Z');
}

bool Scanner::ehCaractereIdentificador(char caractere) {
    return ehLetra(caractere) || ehDigito(caractere);
}

Token Scanner::nextToken() {
    ignorarEspacos();

    const std::size_t posicaoToken = posicao + 1;
    const char caractere = caractereAtual();

    if (posicao >= entrada.size()) {
        return Token(TokenType::END_OF_FILE, "", posicaoToken);
    }

    if (ehDigito(caractere)) {
        const std::size_t inicio = posicao;

        while (ehDigito(caractereAtual())) {
            avancar();
        }

        return Token(
            TokenType::NUMBER,
            entrada.substr(inicio, posicao - inicio),
            posicaoToken
        );
    }

    if (ehLetraMinuscula(caractere)) {
        const std::size_t inicio = posicao;

        avancar();

        while (ehCaractereIdentificador(caractereAtual())) {
            avancar();
        }

        const std::string lexema = entrada.substr(inicio, posicao - inicio);

        if (lexema == "let") {
            return Token(TokenType::LET, lexema, posicaoToken);
        }

        if (lexema == "print") {
            return Token(TokenType::PRINT, lexema, posicaoToken);
        }

        return Token(TokenType::IDENT, lexema, posicaoToken);
    }

    if (caractere == '+') {
        avancar();
        return Token(TokenType::PLUS, "+", posicaoToken);
    }

    if (caractere == '-') {
        avancar();
        return Token(TokenType::MINUS, "-", posicaoToken);
    }

    if (caractere == '*') {
        avancar();
        return Token(TokenType::MULTIPLY, "*", posicaoToken);
    }

    if (caractere == '/') {
        avancar();
        return Token(TokenType::DIVIDE, "/", posicaoToken);
    }

    if (caractere == '=') {
        avancar();
        return Token(TokenType::EQ, "=", posicaoToken);
    }

    if (caractere == ';') {
        avancar();
        return Token(TokenType::SEMICOLON, ";", posicaoToken);
    }

    std::ostringstream mensagem;
    mensagem << "Erro lexico: caractere invalido '";

    const unsigned char caractereSemSinal =
        static_cast<unsigned char>(caractere);

    if (caractereSemSinal >= 32 && caractereSemSinal <= 126) {
        mensagem << caractere;
    } else {
        mensagem << "\\x"
                 << std::uppercase << std::hex << std::setw(2)
                 << std::setfill('0')
                 << static_cast<unsigned int>(caractereSemSinal);
    }

    mensagem << "' na posicao " << posicaoToken << '.';
    throw std::runtime_error(mensagem.str());
}
