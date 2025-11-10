#ifndef PROJETO_ED2_ESTRUTURAS_H
#define PROJETO_ED2_ESTRUTURAS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define M 5
#define P 3
#define MAX_KEYS (M - 1)
#define MIN_KEYS ((M / 2) - 1)

#define TAMANHO_PLACA 8
#define TAMANHO_MODELO 20
#define TAMANHO_MARCA 20
#define TAMANHO_CATEGORIA 15
#define TAMANHO_STATUS 16

typedef struct 
{
    char placa[TAMANHO_PLACA];
    char modelo[TAMANHO_MODELO];
    char marca[TAMANHO_MARCA];
    int ano;
    char categoria[TAMANHO_CATEGORIA];
    int quilometragem;
    char status[TAMANHO_STATUS];
} Veiculo;

typedef struct BTreeNode 
{
    char keys[MAX_KEYS][TAMANHO_PLACA];
    int rrns[MAX_KEYS];
    int children[M];
    int num_keys;
    int parent_rrn;
    bool is_leaf;
    bool modified;
} BTreeNode;

typedef struct PageQueueNode 
{
    BTreeNode *page;
    int rrn;
    struct PageQueueNode *next;
} PageQueueNode;

typedef struct PageQueue 
{
    PageQueueNode *front;
    PageQueueNode *rear;
    int size;
} PageQueue;

typedef struct BTree 
{
    FILE *index_file;
    FILE *data_file;
    FILE *text_file;
    int root_rrn;
    int next_rrn;
    char index_filename[256];
    char data_filename[256];
    char text_filename[256];
    PageQueue *page_queue;
} BTree;

#endif