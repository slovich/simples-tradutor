# Simples Tradutor

Projeto acadêmico desenvolvido para a disciplina **Compiladores**, no curso de Engenharia da Computação. O objetivo é implementar um tradutor de uma linguagem simplificada e executar os programas por meio de um interpretador baseado em pilha.

O projeto utiliza como referência o capítulo 2 do material didático da disciplina, *Um simples tradutor*, com ampliações definidas na atividade acadêmica.

## Objetivos acadêmicos

O desenvolvimento permite aplicar conceitos fundamentais da construção de compiladores:

- Análise léxica;
- Análise sintática descendente recursiva;
- Tradução dirigida pela sintaxe;
- Geração de instruções em notação pós-fixa;
- Representação intermediária por comandos tipados;
- Execução de instruções por meio de uma pilha;
- Armazenamento e recuperação de variáveis;
- Tratamento de erros léxicos, sintáticos e de execução.

## Estado atual

As cinco etapas funcionais previstas foram implementadas e concluídas tecnicamente.

| Etapa | Descrição | Situação |
|---|---|---|
| 1 | Tradutor Aritmético Inicial | Aprovada nos testes executados |
| 2 | Analisador Léxico e Integração com o Parser | Homologada |
| 3 | Identificadores e Atribuições | Homologada |
| 4 | Comando de Impressão | Homologada |
| 5 | Interpretador, Multiplicação e Divisão | Homologada e encerrada tecnicamente |

A Etapa 5 foi homologada pelo Testador com 193 verificações aprovadas e nenhuma reprovação. O Desenvolvedor avaliou o relatório e confirmou o encerramento técnico, sem correções funcionais pendentes identificadas.

## Linguagem implementada

O programa recebe instruções pelo terminal ou por arquivo. A linguagem permite atribuições e instruções de impressão, com expressões aritméticas formadas por números e identificadores.

### Elementos léxicos

- Números inteiros não negativos com um ou mais dígitos, reconhecidos por `[0-9]+`;
- Identificadores conforme a regra `[a-z][a-zA-Z0-9]*`: o primeiro caractere deve ser uma letra minúscula; os seguintes podem ser letras minúsculas, maiúsculas ou dígitos;
- Palavras reservadas `let` e `print`, reconhecidas pelo lexema completo e com distinção entre maiúsculas e minúsculas;
- Operadores `+`, `-`, `*`, `/` e `=`;
- Delimitador `;`;
- Espaços, tabulações e quebras de linha são ignorados durante a análise léxica.

As posições dos caracteres são absolutas e iniciadas em 1, incluindo espaços em branco e quebras de linha.

### Sintaxe

As instruções disponíveis são:

```text
let identificador = expressão;
print expressão;
```

Um programa pode conter uma ou mais instruções de atribuição e impressão.

As expressões aceitam números e identificadores, com os operadores de adição, subtração, multiplicação e divisão.

### Precedência e associatividade

A precedência dos operadores segue a convenção aritmética:

| Prioridade | Operadores |
|---|---|
| Maior | `*` e `/` |
| Menor | `+` e `-` |

Os operadores binários possuem associatividade à esquerda. Por exemplo, `20 / 5 * 2` é interpretado como `(20 / 5) * 2`.

### Exemplo de utilização

Entrada:

```text
let a = 42 + 5;
let b = a - 10;
print a + b;
print 7 / 2;
```

Saída:

```text
84
3.5
```

O programa executa as atribuições, armazena os valores das variáveis e apresenta os resultados das instruções `print`. A tradução pós-fixa é uma representação intermediária utilizada internamente e não é exibida na operação normal.

## Funcionamento interno

A implementação mantém responsabilidades separadas entre os componentes:

- **Scanner:** percorre a entrada e reconhece os elementos léxicos, produzindo tokens.
- **Token:** representa cada elemento reconhecido, armazenando tipo, lexema e posição.
- **Parser:** consome os tokens, verifica a estrutura sintática, aplica precedência e associatividade e gera comandos intermediários tipados em notação pós-fixa.
- **Command:** representa os comandos intermediários, distinguindo explicitamente literais numéricos de referências a variáveis.
- **Interpretador:** executa os comandos gerados pelo Parser, utilizando uma pilha numérica e um mapa de variáveis.
- **Programa principal:** coordena a entrada pelo terminal ou arquivo, a análise, a execução e a apresentação dos resultados ou diagnósticos.

O Parser conclui a análise de toda a entrada antes de encaminhar os comandos ao Interpretador. Assim, erros léxicos ou sintáticos impedem a execução de qualquer instrução do programa.

### Execução e variáveis

O Interpretador executa os comandos de inserção na pilha, armazenamento em variáveis, operações aritméticas e impressão.

- Uma atribuição cria uma variável ou atualiza seu valor.
- O uso de uma variável sem valor definido produz erro de execução controlado.
- A pilha e o mapa de variáveis começam vazios a cada novo programa submetido à execução.
- Cada instrução completa de atribuição ou impressão consome o resultado de sua expressão, mantendo a pilha vazia ao final da instrução válida.

### Operações numéricas

Os cálculos utilizam valores `double`, embora os literais da linguagem de entrada continuem sendo inteiros não negativos.

A saída numérica utiliza representação decimal curta que permite recuperar o mesmo valor `double` em uma conversão de ida e volta (*round-trip*). Valores inteiros são apresentados sem casas decimais desnecessárias; resultados fracionários utilizam ponto como separador decimal. A formatação é independente da configuração regional do sistema.

O Interpretador trata de maneira controlada:
- Divisão por zero, verificada por comparação exata do divisor com `0.0`;
- Literais que não possam ser convertidos para um `double` finito;
- Resultados não finitos de operações aritméticas;
- Uso de variáveis não definidas;
- Subfluxo da pilha.

Um erro de execução interrompe o programa atual e impede a execução dos comandos seguintes. Resultados de instruções `print` já executadas antes do erro são preservados.

## Limitações

A linguagem implementada não contempla:

- Literais numéricos decimais;
- Parênteses;
- Operadores unários;
- Tipos de dados adicionais;
- Estruturas condicionais;
- Estruturas de repetição;
- Funções ou procedimentos.

A ausência desses recursos corresponde ao escopo definido para o projeto.

## Tecnologias e ambiente

- **Linguagem:** C++;
- **Padrão:** C++17;
- **Interface:** linha de comando;
- **Dependências externas:** não são necessárias;
- **Compiladores utilizados na homologação Linux da Etapa 5:** GCC 14.2.0 e Clang 17.0.0;
- **Plataformas consideradas:** Windows e Linux x86_64.

## Compilação

O projeto requer um compilador C++ com suporte ao padrão C++17.

### Windows — GCC/MinGW

Com GCC/MinGW instalado e disponível no `PATH`, execute na raiz do projeto:

```powershell
New-Item -ItemType Directory -Force .\build
g++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -pedantic -I.\src .\src\main.cpp .\src\Parser.cpp .\src\Scanner.cpp .\src\Interpretador.cpp -o .\build\simples-tradutor.exe
```

### Linux — GCC

Execute na raiz do projeto:

```bash
mkdir -p build
g++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -pedantic -Isrc src/main.cpp src/Parser.cpp src/Scanner.cpp src/Interpretador.cpp -o build/simples-tradutor
```

### Linux — Clang

Como alternativa, utilize:

```bash
mkdir -p build
clang++ -std=c++17 -Wall -Wextra -Wconversion -Wshadow -pedantic -Isrc src/main.cpp src/Parser.cpp src/Scanner.cpp src/Interpretador.cpp -o build/simples-tradutor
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

As homologações independentes das Etapas 2 a 5 foram realizadas pelo Testador. A Etapa 1 foi aprovada nos testes automatizados registrados.

### Etapa 1 — Tradutor Aritmético Inicial

Na segunda rodada de testes da Etapa 1, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Expressões válidas | 8 | 8 |
| Expressões inválidas | 13 | 13 |
| Entrada por arquivo | 7 | 7 |
| Interface e menu | 2 | 2 |
| **Total** | **30** | **30** |

A compilação foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem avisos, no ambiente Linux x86_64 utilizado pelo Testador.

### Etapa 2 — Analisador Léxico e Integração com o Parser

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

A compilação Linux foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem erros ou avisos. A compilação Windows 11 com GCC/MinGW foi informada pelo Desenvolvedor e aceita pelo Testador.

### Etapa 3 — Identificadores e Atribuições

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

### Etapa 5 — Interpretador, Multiplicação e Divisão

| Grupo de testes | Verificações |
|---|---:|
| Compilação independente da aplicação CLI | 2 |
| Integridade SHA-256 dos nove fontes | 9 |
| Programas válidos e resultados funcionais | 76 |
| Entradas léxica/sintaticamente inválidas | 38 |
| Entrada por arquivo e variações de arquivo | 4 |
| Atomicidade léxica/sintática, terminal e arquivo | 12 |
| Interrupção e preservação de resultados em erros de execução | 6 |
| Casos numéricos adicionais | 6 |
| Interface, diagnósticos e ausência da tradução pós-fixa | 4 |
| Scanner: compilação e verificações de tokens/posições/identificadores | 8 |
| Interpretador: compilação e verificações diretas | 22 |
| Parser: compilação e verificações de comandos tipados | 6 |
| **Total** | **193** |

A aplicação e os harnesses independentes foram compilados com GCC 14.2.0 e Clang 17.0.0 em Linux x86_64, utilizando C++17 e as opções `-Wall -Wextra -Wconversion -Wshadow -pedantic`, sem erros ou avisos. Os nove arquivos-fonte tiveram seus hashes SHA-256 conferidos e todos coincidiram com os valores declarados pelo Desenvolvedor.

O Testador não realizou compilação independente no Windows nesta rodada. Posteriormente, o Desenvolvedor realizou compilação complementar no Windows 11 com GCC 13.1.0 e executou um teste funcional pontual, sem que isso constitua homologação independente nessa plataforma.

**Resultado registrado pelo Testador: Etapa 5 aprovada, com 193 verificações aprovadas e nenhuma reprovação.** O Desenvolvedor avaliou e aceitou o relatório, encerrando tecnicamente a etapa.

## Organização do projeto

A estrutura local relevante do projeto é organizada da seguinte forma:

```text
simples-tradutor/
├── .gitignore
├── README.md
├── src/
│   ├── Command.h
│   ├── Interpretador.cpp
│   ├── Interpretador.h
│   ├── Parser.cpp
│   ├── Parser.h
│   ├── Scanner.cpp
│   ├── Scanner.h
│   ├── Token.h
│   └── main.cpp
├── docs/
│   ├── contexto/
│   └── desenvolvimento/
└── build/
```

- `src/` — códigos-fonte da aplicação;
- `docs/` — documentação do projeto. Os diretórios `docs/contexto/` e `docs/desenvolvimento/` são destinados ao uso interno e estão excluídos do versionamento pelo `.gitignore`;
- `build/` — arquivos gerados durante a compilação. Esse diretório também está excluído do versionamento.

Somente os arquivos não abrangidos pelas regras de exclusão do `.gitignore` são considerados para versionamento. Os diretórios internos e os artefatos gerados descritos acima não fazem parte do conteúdo versionado ou distribuído pelo GitHub.

## Referências acadêmicas

O projeto utiliza como referências os materiais fornecidos na disciplina:

- **Definição Atividade.docx** — definição e requisitos da atividade;
- **Material Apoio.docx** — material didático de apoio, incluindo o capítulo *Um simples tradutor*.

## Contexto acadêmico

Projeto desenvolvido como atividade prática da disciplina **Compiladores**, do curso de Engenharia da Computação.

---

Este repositório reúne os códigos-fonte e a documentação do Simples Tradutor.
