#include "Parser.h"

#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <vector>

int main() {
    int opcao;
    std::string entrada;

    std::cout << "=== SIMPLES TRADUTOR ===\n\n";
    std::cout << "1 - Digitar expressao\n";
    std::cout << "2 - Ler arquivo\n";
    std::cout << "Escolha uma opcao: ";

    if (!(std::cin >> opcao)) {
        std::cerr << "Erro: opcao invalida.\n";
        return 1;
    }

    std::cin.ignore(10000, '\n');

    if (opcao == 1) {
        std::cout << "Digite a expressao: ";
        std::getline(std::cin, entrada);
    }
    else if (opcao == 2) {
        std::string caminho;
        std::cout << "Informe o caminho do arquivo: ";
        std::getline(std::cin, caminho);

        std::ifstream arquivo(caminho);

        if (!arquivo.is_open()) {
            std::cerr << "Erro: nao foi possivel abrir o arquivo.\n";
            return 1;
        }

        try {
            entrada.assign(
                std::istreambuf_iterator<char>(arquivo),
                std::istreambuf_iterator<char>()
            );
        }
        catch (const std::exception& erro) {
            std::cerr
                << "Erro: falha durante a leitura do arquivo: "
                << erro.what() << '\n';
            return 1;
        }

        if (arquivo.bad()) {
            std::cerr << "Erro: falha durante a leitura do arquivo.\n";
            return 1;
        }
    }
    else {
        std::cerr << "Erro: opcao inexistente.\n";
        return 1;
    }

    try {
        Parser parser(entrada);
        const std::vector<std::string> comandos = parser.parse();

        std::cout << "\nTraducao pos-fixa:\n";

        for (const std::string& comando : comandos) {
            std::cout << comando << '\n';
        }
    }
    catch (const std::exception& erro) {
        std::cerr << "\n" << erro.what() << '\n';
        return 1;
    }

    return 0;
}
