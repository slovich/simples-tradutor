# Simples Tradutor

Projeto acadêmico desenvolvido para a disciplina **Compiladores**, no curso de Engenharia da Computação. O objetivo é implementar, de forma incremental, um tradutor de uma linguagem simplificada para instruções em notação pós-fixa e, em uma etapa posterior, executar essas instruções por meio de um interpretador baseado em pilha.

O projeto utiliza como referência o capítulo 2 do material didático da disciplina, *Um simples tradutor*.

## Objetivos acadêmicos

O desenvolvimento permite aplicar conceitos fundamentais da construção de compiladores:

- Análise léxica;
- Análise sintática descendente recursiva;
- Tradução dirigida pela sintaxe;
- Geração de instruções em notação pós-fixa;
- Execução de instruções por meio de uma pilha;
- Armazenamento e recuperação de variáveis.

Esses conceitos são incorporados progressivamente ao longo das cinco etapas de desenvolvimento.

## Estado atual

- **Etapa 1 — Tradutor Aritmético Inicial:** concluída e aprovada nos testes executados.
- **Etapa 2 — Analisador Léxico e Integração com o Parser:** concluída e homologada.
- **Etapa 3 — Identificadores e Atribuições:** concluída e homologada pelo Testador.
- **Etapa 4 — Comando de Impressão:** implementação concluída e homologada pelo Testador.

A implementação atual recebe um programa pelo terminal ou por arquivo, realiza a análise léxica e sintática e gera uma sequência de instruções pós-fixas para atribuições e comandos de impressão.

## Funcionalidades disponíveis

### Entrada e análise

- Entrada de programas pelo terminal;
- Leitura de programas a partir de arquivo;
- Reconhecimento de números inteiros não negativos com um ou mais dígitos (`[0-9]+`), incluindo `0`;
- Reconhecimento de identificadores conforme a regra `[a-z][a-zA-Z0-9]*` (primeiro caractere obrigatoriamente minúsculo);
- Reconhecimento das palavras reservadas `let` e `print`, diferenciadas de identificadores comuns;
- Reconhecimento dos operadores `+`, `-` e `=`;
- Reconhecimento do delimitador `;`;
- Ignorar espaços, tabulações, retornos de carro e quebras de linha durante a análise léxica;
- Reconhecimento de uma ou mais instruções de atribuição e impressão na mesma entrada;
- Verificação do consumo integral da entrada;
- Tratamento controlado de erros léxicos e sintáticos;
- Indicação de posições absolutas iniciadas em 1, incluindo espaços em branco e quebras de linha.

### Tradução para notação pós-fixa

- Geração de `push <valor>` para números;
- Geração de `push <identificador>` para referências a identificadores em expressões;
- Geração de `add` para adição;
- Geração de `sub` para subtração;
- Geração de `pop <identificador>` para atribuições;
- Geração do comando `print` após os comandos que traduzem a expressão de uma instrução de impressão;
- Preservação da ordem das operações e suporte a múltiplas atribuições e impressões;
- Tradução atômica: os comandos pós-fixos somente são apresentados quando toda a entrada é analisada com sucesso. Em caso de erro léxico ou sintático, nenhuma tradução parcial é exibida.

### Exemplo

Entrada:

```text
let a = 42 + 5;
let b = a - 10;
print a + b;
```

Saída:

```text
push 42
push 5
add
pop a
push a
push 10
sub
pop b
push a
push b
add
print
```

Os comandos gerados representam a tradução das instruções. Nesta versão, as atribuições não são executadas, os valores das variáveis não são armazenados e o comando `print` é apenas traduzido: ele ainda não imprime efetivamente um valor.

## Arquitetura atual

A análise da entrada está organizada em componentes com responsabilidades distintas:

- **Scanner:** percorre a entrada original, reconhece os elementos léxicos e produz tokens.
- **Token:** representa cada elemento reconhecido, armazenando tipo, lexema e posição.
- **Parser:** consome os tokens produzidos pelo Scanner, verifica a estrutura sintática do programa e gera as instruções pós-fixas.
- **Programa principal:** disponibiliza a interface de entrada pelo terminal ou por arquivo e apresenta a tradução ou os diagnósticos.

O Parser consome tokens por meio do Scanner, sem percorrer diretamente os caracteres da entrada original.

## Limitações da versão atual

A implementação ainda não contempla:

- Execução efetiva das instruções pós-fixas;
- Impressão efetiva de valores a partir do comando `print`;
- Interpretador baseado em pilha;
- Armazenamento ou recuperação efetiva dos valores das variáveis;
- Verificação semântica de declaração prévia de identificadores;
- Multiplicação e divisão;
- Números decimais;
- Operadores unários;
- Parênteses;
- Tipos, estruturas condicionais ou estruturas de repetição.

Identificadores não declarados são aceitos sintaticamente e traduzidos normalmente. Isso não representa uma validação semântica nem implica que exista armazenamento de variáveis.

## Tecnologias e ambiente

- **Linguagem:** C++;
- **Padrão:** C++17;
- **Interface:** linha de comando;
- **Dependências externas:** não são necessárias para a implementação atual;
- **Compiladores utilizados na validação Linux:** GCC 14.2.0 e Clang 17.0.0;
- **Plataformas consideradas:** Windows e Linux.

## Compilação

O projeto requer um compilador C++ com suporte ao padrão C++17.

### Windows — GCC/MinGW

Com GCC/MinGW instalado e disponível no `PATH`, execute na raiz do projeto:

```powershell
New-Item -ItemType Directory -Force .\build
g++ -std=c++17 -Wall -Wextra -pedantic .\src\main.cpp .\src\Parser.cpp .\src\Scanner.cpp -o .\build\simples-tradutor.exe
```

### Linux — GCC

Execute na raiz do projeto:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/Parser.cpp src/Scanner.cpp -o build/simples-tradutor
```

### Linux — Clang

Como alternativa, utilize:

```bash
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -pedantic src/main.cpp src/Parser.cpp src/Scanner.cpp -o build/simples-tradutor
```

## Execução

Após a compilação, execute o programa gerado.

No Windows:

```powershell
.\build\simples-tradutor.exe
```

No Linux:

```bash
./build/simples-tradutor
```

O programa apresenta opções para fornecer o programa pelo terminal ou indicar um arquivo de entrada.

## Testes e homologação

### Etapa 1 — Tradutor Aritmético Inicial

Na segunda rodada de homologação da Etapa 1, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Expressões válidas | 8 | 8 |
| Expressões inválidas | 13 | 13 |
| Entrada por arquivo | 7 | 7 |
| Interface e menu | 2 | 2 |
| **Total** | **30** | **30** |

A compilação foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem avisos, no ambiente Linux x86_64 utilizado pelo Testador.

### Etapa 2 — Analisador Léxico e Integração com o Parser

Na homologação da Etapa 2, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Estrutura e arquivos | 6 | 6 |
| Compilação | 4 | 4 |
| Expressões válidas e tradução | 11 | 11 |
| Erros sintáticos | 10 | 10 |
| Erros léxicos | 7 | 7 |
| Posições léxicas | 8 | 8 |
| Scanner e EOF | 3 | 3 |
| Entrada por arquivo | 10 | 10 |
| Menu | 2 | 2 |
| Arquitetura | 3 | 3 |
| **Total** | **64** | **64** |

A compilação Linux foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem erros ou avisos. A compilação Windows 11 com GCC/MinGW foi informada como bem-sucedida pelo Desenvolvedor; a evidência foi aceita pelo Testador.

### Etapa 3 — Identificadores e Atribuições

Na primeira rodada de homologação da Etapa 3, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Estrutura e arquitetura | 12 | 12 |
| Compilação C++17 e harness | 6 | 6 |
| Traduções válidas | 16 | 16 |
| Entradas inválidas e erros controlados | 20 | 20 |
| Atomicidade da tradução | 6 | 6 |
| Scanner, tokens, EOF e posições | 10 | 10 |
| Entrada por arquivo | 11 | 11 |
| Menu e encerramento controlado | 3 | 3 |
| **Total** | **84** | **84** |

A compilação Linux foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem erros ou avisos. A compilação Windows 11 com GCC/MinGW foi informada pelo Desenvolvedor, mas não reproduzida independentemente pelo Testador nesta rodada.

**Resultado registrado pelo Testador: Etapa 3 aprovada.**

### Etapa 4 — Comando de Impressão

Na homologação da Etapa 4, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Estrutura dos arquivos | 6 | 6 |
| Compilação e arquitetura | 11 | 11 |
| Scanner, tokens e posições | 17 | 17 |
| Traduções válidas e entradas por arquivo | 29 | 29 |
| Rejeição de entradas inválidas | 22 | 22 |
| Atomicidade da tradução | 8 | 8 |
| Interface e tratamento de arquivos | 4 | 4 |
| **Total** | **97** | **97** |

A compilação foi aprovada com GCC 14.2.0 e Clang 17.0.0 em Linux x86_64, utilizando C++17 e as opções `-Wall -Wextra -pedantic`, sem erros ou avisos. Não foi realizada compilação independente no Windows nesta rodada.

**Resultado registrado pelo Testador: Etapa 4 aprovada.**

A homologação confirma a tradução de instruções `print` para o comando pós-fixo `print`, inclusive em programas que combinam atribuições e impressões. Não houve implementação de interpretador ou impressão efetiva de valores nesta etapa.

## Organização do projeto

A estrutura geral do repositório é organizada nos seguintes diretórios:

- `src/` — códigos-fonte da aplicação;
- `docs/` — documentação do projeto;
- `assets/` — recursos complementares;
- `build/` — arquivos gerados durante a compilação;
- `testes/` — materiais relacionados aos testes;
- `arquivos_terceiros/` — bibliotecas e outros artefatos de terceiros, quando necessários.

Os diretórios de uso interno e os artefatos gerados podem ser excluídos do versionamento conforme as regras do `.gitignore`.

## Referências acadêmicas

O projeto utiliza como referências os materiais fornecidos na disciplina:

- **Definição Atividade.docx** — definição e requisitos da atividade;
- **Material Apoio.docx** — material didático de apoio, incluindo o capítulo *Um simples tradutor*.

## Contexto acadêmico

Projeto desenvolvido como atividade prática da disciplina **Compiladores**, do curso de Engenharia da Computação.

---

Este repositório reúne os códigos-fonte e a documentação do desenvolvimento incremental do Simples Tradutor.
