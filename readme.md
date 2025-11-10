# Sistema de Locação de Veículos (Árvore B)

Este projeto implementa um sistema de gerenciamento de veículos utilizando árvore B como estrutura de índice, com suporte a cache, persistência em arquivo e interface interativa em terminal.
Essa é uma implementação de um banco de dados simplificado, Árvores B são a base por trás de grandes Bancos de Dados como MySQL, Apple HFS+, NTFS da Microsoft, AIX (JFS2).
A implementação em código C puro visa destrinchar as estruturas de dados, comunicação direta com o harware e manejamento de memória em linguagem de baixo nível, com fácil possibilidade de expansão para gravação de arquivos em cloud para uso real.

---

Estrutura de Pastas:

JoãoGabrielBerti_241042356/

    │
    ├── arvoreB/
        │ ├── arvoreB.c
        │ └── arvoreB.h
    │ → Implementação da árvore B (criação, inserção, remoção, busca, impressão, etc.)
    │
    ├── auxiliares/
        │ ├── auxiliares.c
        │ └── auxiliares.h
    │ → Funções auxiliares de E/S e manipulação de texto (normalização de placa, escrita em arquivo texto).
    │
    ├── fila/
        │ ├── fila.c
        │ └── fila.h
    │ → Implementação da fila de páginas (cache) utilizada para armazenar páginas da árvore B em memória.
    │
    ├── interface/
        │├── interface.c
        │ └── interface.h
    │ → Contém o main() e o menu principal do sistema. É o único arquivo executável diretamente.
    │
    ├── output/
    │ → Diretório reservado para saídas e arquivos gerados (.idx, .dat, .txt).
    │
    ├── veiculos/
        │ ├── operacoes_veiculos.c
        │ └── operacoes_veiculos.h
    │ → Manipulação de dados de veículos (leitura, escrita, marcação como removido, impressão de dados).
    │
    └── estruturas.h
    → Define todas as estruturas principais:

    Veiculo → Registro de dados.
    BTreeNode → Nó da árvore B.
    PageQueue → Fila de páginas (cache).
    BTree → Estrutura que representa a árvore e arquivos associados.

---

## Execução

Para compilar e executar o sistema:

    Execute apenas o arquivo interface.c, é nele que fica a função de menu e a main.


O programa exibirá o menu principal, permitindo:

    Inserir veículos
    Buscar por placa
    Remover veículos
    Imprimir árvore e cache
    Reconstruir o arquivo texto (veiculos.txt)

Observações:

    Os arquivos arvoreB.c, fila.c, auxiliares.c e operacoes_veiculos.c são incluídos diretamente em interface.c.
    O programa utiliza três arquivos principais em disco:
    btree_M.idx → índice da árvore B
    veiculos.dat → dados binários dos veículos
    veiculos.txt → saída textual formatada

Autor: João Gabriel Berti