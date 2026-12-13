# Simples Tradutor

Projeto acadêmico desenvolvido para a disciplina **Compiladores**, no curso de Engenharia da Computação. O objetivo é implementar, de forma incremental, um tradutor de expressões aritméticas para instruções em notação pós-fixa e, nas etapas previstas, executar essas instruções por meio de um interpretador baseado em pilha.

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

**Etapa 1 — Tradutor Aritmético Inicial: concluída e aprovada nos testes executados.**

**Etapa 2 — Analisador Léxico e Integração com o Parser: implementação concluída e homologada pelo Testador.**

A implementação atual recebe uma expressão aritmética pelo terminal ou por arquivo, realiza a análise léxica e sintática e gera uma sequência de instruções pós-fixas.

### Funcionalidades disponíveis

- Entrada de expressão pelo terminal;
- Leitura de expressão a partir de arquivo;
- Reconhecimento de números inteiros não negativos com um ou mais dígitos (`[0-9]+`), incluindo `0`;
- Reconhecimento dos operadores de adição (`+`) e subtração (`-`);
- Ignorar espaços, tabulações e quebras de linha durante a análise léxica;
- Geração das instruções `push`, `add` e `sub`;
- Análise léxica realizada por um Scanner independente;
- Representação estruturada dos tokens, contendo tipo, lexema e posição;
- Integração do Parser com o Scanner por meio de tokens;
- Identificação e comunicação controlada de erros léxicos e sintáticos;
- Indicação da posição de caracteres inválidos, com contagem absoluta iniciada em 1;
- Verificação do consumo integral da entrada;
- Tratamento controlado de falhas durante a leitura de arquivos.

### Exemplo

Entrada:

```text
289-85+69
```

Saída:

```text
push 289
push 85
sub
push 69
add
```

### Arquitetura atual

A análise da entrada está organizada em componentes com responsabilidades distintas:

- **Scanner:** percorre a entrada, reconhece os elementos léxicos e produz tokens.
- **Token:** representa cada elemento reconhecido, armazenando seu tipo, lexema e posição.
- **Parser:** consome os tokens produzidos pelo Scanner, verifica a estrutura sintática da expressão e gera as instruções pós-fixas.

O Parser não percorre diretamente os caracteres da entrada original.

### Limitações da versão atual

A implementação ainda não contempla:

- Números decimais;
- Identificadores e variáveis;
- Declarações e atribuições;
- Instrução `print` na linguagem de entrada;
- Multiplicação e divisão;
- Parênteses e operadores unários;
- Interpretador das instruções pós-fixas.

Esses recursos pertencem à evolução planejada do projeto e não devem ser confundidos com funcionalidades já disponíveis.

## Tecnologias e ambiente

- **Linguagem:** C++;
- **Padrão:** C++17;
- **Interface:** linha de comando;
- **Dependências externas:** não são necessárias para a implementação atual;
- **Compiladores utilizados na validação:** GCC 14.2.0 e Clang 17.0.0;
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

O programa apresenta opções para fornecer a expressão pelo terminal ou indicar um arquivo de entrada.

## Testes e homologação

### Etapa 1

Na segunda rodada de homologação da Etapa 1, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Expressões válidas | 8 | 8 |
| Expressões inválidas | 13 | 13 |
| Entrada por arquivo | 7 | 7 |
| Interface e menu | 2 | 2 |
| **Total** | **30** | **30** |

A compilação foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem avisos, no ambiente Linux x86_64 utilizado pelo Testador.

### Etapa 2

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

A compilação Linux foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem erros ou avisos. A compilação Windows 11 com GCC/MinGW também foi informada como bem-sucedida pelo Desenvolvedor, sem erros ou avisos; essa evidência não foi reproduzida independentemente pelo Testador.

**Resultado registrado pelo Testador: Etapa 2 aprovada.**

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
