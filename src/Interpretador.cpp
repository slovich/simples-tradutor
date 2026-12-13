#include "Interpretador.h"

#include <array>
#include <charconv>
#include <cmath>
#include <ostream>
#include <stdexcept>
#include <string>
#include <system_error>
#include <unordered_map>
#include <vector>

namespace {

double converterLiteral(const std::string& literal) {
    double valor = 0.0;
    const char* inicio = literal.data();
    const char* fim = inicio + literal.size();
    const auto conversao = std::from_chars(inicio, fim, valor, std::chars_format::general);

    if (conversao.ec != std::errc{} || conversao.ptr != fim || !std::isfinite(valor)) {
        throw std::runtime_error(
            "Erro de execução: conversão numérica inválida ou literal fora da faixa '" +
            literal + "'."
        );
    }
    return valor;
}

std::string formatarDouble(double valor) {
    std::array<char, 128> buffer{};
    const auto conversao = std::to_chars(
        buffer.data(), buffer.data() + buffer.size(), valor, std::chars_format::general
    );

    if (conversao.ec != std::errc{}) {
        throw std::runtime_error("Erro de execução: falha ao formatar resultado numérico.");
    }
    return std::string(buffer.data(), conversao.ptr);
}

void exigirPilha(const std::vector<double>& pilha, std::size_t quantidade,
                 const std::string& comando) {
    if (pilha.size() < quantidade) {
        throw std::runtime_error(
            "Erro de execução: subfluxo da pilha durante o comando '" + comando + "'."
        );
    }
}

} // namespace

void Interpretador::executar(const std::vector<Command>& comandos, std::ostream& saida) const {
    std::vector<double> pilha;
    std::unordered_map<std::string, double> variaveis;

    for (const Command& comando : comandos) {
        switch (comando.tipo) {
            case CommandType::PUSH_LITERAL:
                pilha.push_back(converterLiteral(comando.operando));
                break;

            case CommandType::PUSH_VARIABLE: {
                const auto it = variaveis.find(comando.operando);
                if (it == variaveis.end()) {
                    throw std::runtime_error(
                        "Erro de execução: variável '" + comando.operando + "' não definida."
                    );
                }
                pilha.push_back(it->second);
                break;
            }

            case CommandType::POP:
                exigirPilha(pilha, 1, "pop");
                variaveis[comando.operando] = pilha.back();
                pilha.pop_back();
                break;

            case CommandType::ADD:
            case CommandType::SUB:
            case CommandType::MUL:
            case CommandType::DIV: {
                const char* nome = "add";
                switch (comando.tipo) {
                    case CommandType::SUB: nome = "sub"; break;
                    case CommandType::MUL: nome = "mul"; break;
                    case CommandType::DIV: nome = "div"; break;
                    default: break;
                }
                exigirPilha(pilha, 2, nome);
                const double direito = pilha.back();
                pilha.pop_back();
                const double esquerdo = pilha.back();
                pilha.pop_back();

                if (comando.tipo == CommandType::DIV && direito == 0.0) {
                    throw std::runtime_error(
                        "Erro de execução: divisão por zero (comando 'div', divisor 0.0)."
                    );
                }

                double resultado = 0.0;
                switch (comando.tipo) {
                    case CommandType::ADD: resultado = esquerdo + direito; break;
                    case CommandType::SUB: resultado = esquerdo - direito; break;
                    case CommandType::MUL: resultado = esquerdo * direito; break;
                    case CommandType::DIV: resultado = esquerdo / direito; break;
                    default: break;
                }

                if (!std::isfinite(resultado)) {
                    throw std::runtime_error(
                        "Erro de execução: a operação '" + std::string(nome) +
                        "' produziu resultado não finito."
                    );
                }
                pilha.push_back(resultado);
                break;
            }

            case CommandType::PRINT:
                exigirPilha(pilha, 1, "print");
                saida << formatarDouble(pilha.back()) << '\n';
                pilha.pop_back();
                break;
        }
    }

    if (!pilha.empty()) {
        throw std::runtime_error(
            "Erro de execução: a pilha não ficou vazia ao término do programa."
        );
    }
}
