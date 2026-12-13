# Tradutor Simples de Expressões Aritméticas

Projeto acadêmico desenvolvido como atividade da disciplina **Compiladores**, com o objetivo de implementar um tradutor simples de expressões aritméticas para notação pós-fixa.

## Sobre o projeto

O projeto é baseado no capítulo 2 do material didático da disciplina, intitulado *Um simples tradutor*.

A proposta consiste em desenvolver um programa capaz de reconhecer instruções de uma linguagem simplificada, realizar sua análise sintática e gerar uma sequência de instruções em notação pós-fixa.

O desenvolvimento busca explorar conceitos fundamentais da construção de compiladores, utilizando uma abordagem didática que permita compreender as principais etapas envolvidas no processo de tradução.

## Objetivos acadêmicos

O desenvolvimento contempla o estudo e a aplicação dos seguintes conceitos:

- Análise léxica;
- Análise sintática descendente recursiva;
- Tradução dirigida pela sintaxe;
- Geração de instruções em notação pós-fixa;
- Execução de instruções por meio de um interpretador baseado em pilha.

## Linguagem de entrada

A linguagem utilizada pelo tradutor possui uma sintaxe simplificada, permitindo declarações de variáveis, atribuições e instruções de impressão.

Exemplo:
let a = 42 + 5;
print a + 6;


## Notação de saída

A tradução produz uma sequência de instruções pós-fixas, utilizando operações como:

| Instrução | Finalidade                |
| --------- | ------------------------- |
| `push`    | Inserir um valor na pilha |
| `pop`     | Remover um valor da pilha |
| `add`     | Realizar uma adição       |
| `sub`     | Realizar uma subtração    |
| `print`   | Exibir um resultado       |

O projeto também contempla os operadores de multiplicação (`*`) e divisão (`/`), como requisito adicional da atividade acadêmica.

## Referências acadêmicas

O desenvolvimento utiliza como referências principais os seguintes materiais fornecidos na disciplina:

- **Definição Atividade.docx** – documento com a definição e os requisitos da atividade.
- **Material Apoio.docx** – material didático de apoio, incluindo o capítulo *Um simples tradutor*.

## Contexto acadêmico

Projeto desenvolvido como atividade prática da disciplina **Compiladores**, no curso de Engenharia da Computação.

---

*Este repositório reúne os códigos-fonte e a documentação relacionados ao desenvolvimento do projeto.*
