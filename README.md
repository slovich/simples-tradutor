# Simples Tradutor

Projeto acadêmico desenvolvido para a disciplina **Compiladores**, no curso de Engenharia da Computação. O objetivo é implementar, de forma incremental, um tradutor de uma linguagem simplificada para instruções em notação pós-fixa e, nas etapas previstas, executar essas instruções por meio de um interpretador baseado em pilha.

O projeto utiliza como referência o capítulo 2 do material didático da disciplina, *Um simples tradutor*.

## Objetivos acadêmicos

O desenvolvimento permite aplicar conceitos fundamentais da construção de compiladores:

- Análise léxica;
- Análise sintática descendente recursiva;
- Tradução dirigida pela sintaxe;
- Geração de instruções em notação pós-fixa;
- Execução de instruções por meio de uma pilha;
- Armazenamento e recuperação de variáveis.

Esses conceitos serão incorporados progressivamente ao longo das cinco etapas de desenvolvimento.

## Estado atual

**Etapa 1 — Tradutor Aritmético Inicial: implementação concluída e testes técnicos aprovados.**

A implementação atual recebe uma expressão pelo terminal ou por arquivo e a traduz para uma sequência de instruções pós-fixas.

### Funcionalidades disponíveis

- Entrada de expressão pelo terminal;
- Leitura de expressão a partir de arquivo;
- Reconhecimento de números inteiros positivos de um dígito (`0` a `9`);
- Reconhecimento dos operadores de adição (`+`) e subtração (`-`);
- Geração das instruções `push`, `add` e `sub`;
- Identificação e comunicação de erros sintáticos;
- Verificação do consumo integral da entrada;
- Tratamento controlado de falhas durante a leitura de arquivos.

### Exemplo

Entrada:

```text
8+5-7+9
```

Saída:

```text
push 8
push 5
add
push 7
sub
push 9
add
```

### Limitações da versão atual

A implementação da Etapa 1 ainda não contempla:

- Números com múltiplos dígitos;
- Números decimais;
- Identificadores e variáveis;
- Declarações e atribuições;
- Instrução `print` na linguagem de entrada;
- Multiplicação e divisão;
- Parênteses e operadores unários;
- Scanner independente;
- Interpretador das instruções pós-fixas.

Esses recursos pertencem à evolução planejada do projeto e não devem ser confundidos com funcionalidades já disponíveis.

## Tecnologias e ambiente

- **Linguagem:** C++;
- **Padrão:** C++17;
- **Interface:** linha de comando;
- **Dependências externas:** não são necessárias para a implementação atual;
- **Compilador utilizado no desenvolvimento:** GCC/MinGW;
- **Compiladores utilizados na homologação:** GCC 14.2.0 e Clang 17.0.0.

## Compilação

No Windows, com GCC/MinGW instalado e disponível no `PATH`, execute na raiz do projeto:

```powershell
g++ -std=c++17 -Wall -Wextra -pedantic .\src\main.cpp .\src\Parser.cpp -o .\build\simples-tradutor.exe
```

O diretório `build` deve existir antes da compilação.

## Execução

Após a compilação, execute o programa gerado:

```powershell
.\build\simples-tradutor.exe
```

O programa apresenta opções para fornecer a expressão pelo terminal ou indicar um arquivo de entrada.

## Testes

Na segunda rodada de homologação da Etapa 1, foram obtidos os seguintes resultados:

| Grupo de testes | Aprovados | Total |
|---|---:|---:|
| Expressões válidas | 8 | 8 |
| Expressões inválidas | 13 | 13 |
| Entrada por arquivo | 7 | 7 |
| Interface e menu | 2 | 2 |
| **Total** | **30** | **30** |

A compilação também foi aprovada com GCC 14.2.0 e Clang 17.0.0, sem avisos, no ambiente Linux x86_64 utilizado pelo Testador.

Os relatórios de homologação e os materiais de desenvolvimento estão organizados na documentação do projeto.

## Organização do projeto

A estrutura geral do repositório é organizada nos seguintes diretórios:

- `src/` — códigos-fonte da aplicação;
- `docs/` — documentação do projeto;
- `docs/contexto/` — documentos internos de continuidade dos agentes, mantidos localmente;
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
