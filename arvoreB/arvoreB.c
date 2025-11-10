#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "arvoreB.h"

// Funcoes leitura/escrita de nos

/*
Lê um nó da árvore B a partir do arquivo de índice.
Primeiro verifica se o nó já está em cache (na fila page_queue); se estiver, apenas o move para o final da fila (LRU).
Se o cache estiver cheio, remove o nó menos recentemente usado.
Caso o nó não esteja em cache, o lê diretamente do arquivo, define modified = false e o adiciona à fila.
Retorna o ponteiro para o nó carregado.
*/
BTreeNode* read_node(BTree *tree, int rrn) 
{
    if (rrn < 0) 
        return NULL;
    
    BTreeNode *cached = queue_find(tree->page_queue, rrn);
    if (cached != NULL) 
    {
        queue_move_to_end(tree->page_queue, rrn);
        return cached;
    }
    
    if (queue_is_full(tree->page_queue)) 
    {
        queue_remove_lru(tree->page_queue, tree);
    }
    
    BTreeNode *node = (BTreeNode*)malloc(sizeof(BTreeNode));
    long offset = sizeof(int) * 2 + rrn * sizeof(BTreeNode);
    
    fseek(tree->index_file, offset, SEEK_SET);
    fread(node, sizeof(BTreeNode), 1, tree->index_file);
    node->modified = false;
    
    queue_add(tree->page_queue, node, rrn);
    return node;
}

/*
Escreve um nó da árvore B no arquivo de índice.
Calcula o deslocamento correto no arquivo com base no rrn.
Grava o conteúdo completo do nó e força o flush (fflush) para garantir a escrita.
Marca o nó como não modificado (modified = false).
*/
void write_node(BTree *tree, BTreeNode *node, int rrn) 
{
    long offset = sizeof(int) * 2 + rrn * sizeof(BTreeNode);
    fseek(tree->index_file, offset, SEEK_SET);
    fwrite(node, sizeof(BTreeNode), 1, tree->index_file);
    fflush(tree->index_file);
    node->modified = false;
}

int allocate_node(BTree *tree) 
{
    return tree->next_rrn++;
}

// funcoes de insercao

/*
Divide um nó filho cheio em dois nós, seguindo a lógica padrão de divisão da árvore B.
Lê o nó filho que será dividido.
Cria um novo nó e transfere metade das chaves e ponteiros do nó cheio para o novo nó.
Move a chave do meio para o nó pai, abrindo espaço para o novo filho.
Atualiza o número de chaves, ponteiros e marca os nós como modificados.
Escreve as alterações e adiciona o novo nó ao cache (fila).
Função responsável por manter o balanceamento da árvore durante inserções.
*/
void split_child(BTree *tree, BTreeNode *parent, int parent_rrn, int child_index) 
{
    BTreeNode *full_child = read_node(tree, parent->children[child_index]);
    
    BTreeNode *new_child = (BTreeNode*)calloc(1, sizeof(BTreeNode));
    new_child->is_leaf = full_child->is_leaf;
    new_child->num_keys = MIN_KEYS;
    
    int mid = MIN_KEYS;
    
    for (int i = 0; i < MIN_KEYS; i++) 
    {
        strncpy(new_child->keys[i], full_child->keys[mid + 1 + i], TAMANHO_PLACA);
        new_child->rrns[i] = full_child->rrns[mid + 1 + i];
    }
    
    if (!full_child->is_leaf) 
    {
        for (int i = 0; i <= MIN_KEYS; i++) 
        {
            new_child->children[i] = full_child->children[mid + 1 + i];
        }
    }
    
    full_child->num_keys = MIN_KEYS;
    
    for (int i = parent->num_keys; i > child_index; i--) 
    {
        parent->children[i + 1] = parent->children[i];
    }
    
    int new_child_rrn = allocate_node(tree);
    parent->children[child_index + 1] = new_child_rrn;
    
    for (int i = parent->num_keys - 1; i >= child_index; i--) 
    {
        strncpy(parent->keys[i + 1], parent->keys[i], TAMANHO_PLACA);
        parent->rrns[i + 1] = parent->rrns[i];
    }
    
    strncpy(parent->keys[child_index], full_child->keys[mid], TAMANHO_PLACA);
    parent->rrns[child_index] = full_child->rrns[mid];
    parent->num_keys++;
    
    parent->modified = true;
    full_child->modified = true;
    new_child->modified = true;
    
    write_node(tree, full_child, parent->children[child_index]);
    
    if (queue_is_full(tree->page_queue)) 
        queue_remove_lru(tree->page_queue, tree);

    queue_add(tree->page_queue, new_child, new_child_rrn);
}

/*
Insere recursivamente uma nova chave (placa) na árvore.
Se o nó for folha: insere a chave na posição correta e marca como modificado.
Se o nó for interno: identifica o filho adequado e, caso o filho esteja cheio, realiza um split antes de prosseguir.
A função é chamada recursivamente até a inserção final em um nó folha.
*/
void insert_recursive(BTree *tree, BTreeNode *node, int node_rrn, const char *placa, int data_rrn) 
{
    int i = node->num_keys - 1;
    
    if (node->is_leaf) 
    {
        while (i >= 0 && strcmp(placa, node->keys[i]) < 0) 
        {
            strncpy(node->keys[i + 1], node->keys[i], TAMANHO_PLACA);
            node->rrns[i + 1] = node->rrns[i];
            i--;
        }
        
        strncpy(node->keys[i + 1], placa, TAMANHO_PLACA);
        node->rrns[i + 1] = data_rrn;
        node->num_keys++;
        node->modified = true;
    } 
    else 
    {
        while (i >= 0 && strcmp(placa, node->keys[i]) < 0) 
        {
            i--;
        }
        i++;
        
        BTreeNode *child = read_node(tree, node->children[i]);
        
        if (child->num_keys == MAX_KEYS) 
        {
            split_child(tree, node, node_rrn, i);
            
            if (strcmp(placa, node->keys[i]) > 0) 
                i++;
            
            child = read_node(tree, node->children[i]);
        }
        
        insert_recursive(tree, child, node->children[i], placa, data_rrn);
    }
}

/*
Gerencia a inserção de uma nova chave no nível superior da árvore.
Se a árvore estiver vazia, cria o nó raiz e o adiciona ao cache.
Caso a raiz esteja cheia, cria uma nova raiz e divide a antiga (chamando split_child).
Em seguida, chama insert_recursive para inserir a nova chave.
Função principal usada externamente para inserir novas entradas na árvore.
*/
void insert_bt(BTree *tree, const char *placa, int data_rrn) 
{
    if (tree->root_rrn == -1) 
    {
        BTreeNode *root = (BTreeNode*)calloc(1, sizeof(BTreeNode));
        strncpy(root->keys[0], placa, TAMANHO_PLACA);
        root->rrns[0] = data_rrn;
        root->num_keys = 1;
        root->is_leaf = true;
        root->parent_rrn = -1;
        root->modified = true;
        
        tree->root_rrn = allocate_node(tree);
        
        if (queue_is_full(tree->page_queue)) 
            queue_remove_lru(tree->page_queue, tree);
        
        queue_add(tree->page_queue, root, tree->root_rrn);
        
        return;
    }
    
    BTreeNode *root = read_node(tree, tree->root_rrn);
    
    if (root->num_keys == MAX_KEYS) 
    {
        BTreeNode *new_root = (BTreeNode*)calloc(1, sizeof(BTreeNode));
        new_root->is_leaf = false;
        new_root->children[0] = tree->root_rrn;
        
        int new_root_rrn = allocate_node(tree);
        tree->root_rrn = new_root_rrn;
        
        split_child(tree, new_root, new_root_rrn, 0);
        
        if (queue_is_full(tree->page_queue)) 
            queue_remove_lru(tree->page_queue, tree);
        
        queue_add(tree->page_queue, new_root, new_root_rrn);
        
        insert_recursive(tree, new_root, new_root_rrn, placa, data_rrn);
    } 
    else 
        insert_recursive(tree, root, tree->root_rrn, placa, data_rrn);
}

// Funcoes de busca

/*
Realiza a busca recursiva por uma placa dentro da árvore.
Lê o nó correspondente ao rrn.
Percorre suas chaves comparando com a placa buscada.
Se encontrar, retorna o data_rrn associado.
Se não encontrar e o nó for folha, retorna -1; caso contrário, continua a busca no filho apropriado.
*/
int search_recursive_bt(BTree *tree, int node_rrn, const char *placa) 
{
    if (node_rrn == -1) 
        return -1;
    
    BTreeNode *node = read_node(tree, node_rrn);
    
    int i = 0;
    while (i < node->num_keys && strcmp(placa, node->keys[i]) > 0) 
    {
        i++;
    }
    
    if (i < node->num_keys && strcmp(placa, node->keys[i]) == 0) 
        return node->rrns[i];
    
    if (node->is_leaf) 
        return -1;
    
    return search_recursive_bt(tree, node->children[i], placa);
}

/*
Interface pública para busca de um veículo pela placa.
Verifica se a árvore está vazia.
Normaliza o formato da placa (removendo diferenças de maiúsculas, traços etc.).
Chama search_recursive_bt e exibe o resultado: se encontrado, 
lê e imprime os dados do veículo chamando read_veiculo e print_veiculo; 
caso contrário, informa que não foi encontrado.
*/
void search_bt(BTree *tree, const char *placa) 
{
    if (tree->root_rrn == -1) 
    {
        printf("Arvore vazia\n");
        return;
    }
    
    char placa_busca[100];
    strncpy(placa_busca, placa, sizeof(placa_busca) - 1);
    placa_busca[sizeof(placa_busca) - 1] = '\0';
    normalizar_placa(placa_busca);
    
    printf("\nBuscando placa: '%s'\n", placa_busca);
    
    int data_rrn = search_recursive_bt(tree, tree->root_rrn, placa_busca);
    
    if (data_rrn == -1) 
    {
        printf("Placa '%s' nao encontrada\n", placa_busca);
        return;
    }
    
    printf("\nVeiculo encontrado\n");

    Veiculo veiculo;
    if (read_veiculo(tree, data_rrn, &veiculo)) 
        print_veiculo(&veiculo);
    
}

// Funcoes de remocao

bool remove_bt(BTree *tree, const char *placa) 
{
    if (tree->root_rrn == -1) 
    {
        printf("Arvore vazia\n");
        return false;
    }
    
    int data_rrn = search_recursive_bt(tree, tree->root_rrn, placa);
    
    if (data_rrn == -1) 
    {
        printf("Placa '%s' nao encontrada\n", placa);
        return false;
    }
    
    mark_removed(tree, data_rrn);
    
    BTreeNode *root = read_node(tree, tree->root_rrn);
    
    for (int i = 0; i < root->num_keys; i++) 
    {
        if (strcmp(placa, root->keys[i]) == 0) 
        {
            for (int j = i; j < root->num_keys - 1; j++) 
            {
                strncpy(root->keys[j], root->keys[j + 1], TAMANHO_PLACA);
                root->rrns[j] = root->rrns[j + 1];
            }

            root->num_keys--;
            root->modified = true;
            
            printf("Veiculo removido com sucesso\n");
            rebuild_filetxt(tree);
            return true;
        }
    }
    
    return false;
}

// Funcoes de print

void print_node_bt(BTree *tree, int rrn, int level) 
{
    if (rrn == -1) return;
    
    BTreeNode *node = read_node(tree, rrn);
    
    for (int i = 0; i < level; i++) printf("  ");
    printf("RNN=%d [", rrn);
    
    for (int i = 0; i < node->num_keys; i++) 
    {
        printf("%s", node->keys[i]);
        if (i < node->num_keys - 1) printf(", ");
    }
    printf("]\n");
    
    if (!node->is_leaf) 
    {
        for (int i = 0; i <= node->num_keys; i++) 
        {
            print_node_bt(tree, node->children[i], level + 1);
        }
    }
}

void print_bt(BTree *tree) 
{
    if (tree->root_rrn == -1) 
    {
        printf("Arvore vazia!\n");
        return;
    }
    
    printf("\n    Estrutura da Arvore B    \n");
    print_node_bt(tree, tree->root_rrn, 0);
    
    printf("\n    Cache (%d/%d)    \n", tree->page_queue->size, P);

    PageQueueNode *current = tree->page_queue->front;
    int pos = 1;
    while (current != NULL) 
    {
        printf("%d. RNN=%d %s\n", pos++, current->rrn, 
               current->page->modified ? "[MOD]" : "");
        current = current->next;
    }
    printf("\n");
}

// Funcoes de carregamento

void load_data_bt(BTree *tree) 
{
    fseek(tree->data_file, 0, SEEK_END);
    long file_size = ftell(tree->data_file);
    
    if (file_size == 0) 
    {
        printf("Arquivo de dados vazio\n");
        return;
    }
    
    size_t tamanho_registro = sizeof(Veiculo);
    int num_registros = file_size / tamanho_registro;
    
    printf("\nCarregando veiculos do arquivo veiculos.dat\n");
    printf("Numero de registros: %d\n\n", num_registros);
    
    fseek(tree->data_file, 0, SEEK_SET);
    
    int carregados = 0;
    
    for (int rrn = 0; rrn < num_registros; rrn++) 
    {
        Veiculo veiculo;
        memset(&veiculo, 0, sizeof(Veiculo));
        
        size_t registros_lidos = fread(&veiculo, tamanho_registro, 1, tree->data_file);
        
        if (registros_lidos != 1) 
            continue;
        
        veiculo.placa[TAMANHO_PLACA - 1] = '\0';
        veiculo.modelo[TAMANHO_MODELO - 1] = '\0';
        veiculo.marca[TAMANHO_MARCA - 1] = '\0';
        veiculo.categoria[TAMANHO_CATEGORIA - 1] = '\0';
        veiculo.status[TAMANHO_STATUS - 1] = '\0';
        
        normalizar_placa(veiculo.placa);
        
        int placa_valida = 0;
        for (int i = 0; i < TAMANHO_PLACA; i++) 
        {
            if ((veiculo.placa[i] >= 'A' && veiculo.placa[i] <= 'Z') || (veiculo.placa[i] >= '0' && veiculo.placa[i] <= '9')) 
            {
                placa_valida = 1;
                break;
            }
        }
        
        if (!placa_valida) 
            continue;
        
        if (strstr(veiculo.status, "Removido") != NULL) 
            continue;
        
        insert_bt(tree, veiculo.placa, rrn);
        append_veiculo(tree, &veiculo, rrn);
        carregados++;
    }
    
    printf("Veiculos carregados: %d\n\n", carregados);
}

// Funcoes de criacao e gerenciamento

BTree* create_bt(const char *index_file, const char *data_file, const char *text_file) 
{
    BTree *tree = (BTree*)malloc(sizeof(BTree));
    strcpy(tree->index_filename, index_file);
    strcpy(tree->data_filename, data_file);
    strcpy(tree->text_filename, text_file);
    
    tree->index_file = fopen(index_file, "wb+");
    if (!tree->index_file) 
    {
        free(tree);
        return NULL;
    }
    
    tree->data_file = fopen(data_file, "rb+");

    if (!tree->data_file) 
        tree->data_file = fopen(data_file, "wb+");
    
    tree->text_file = fopen(text_file, "w");

    if (!tree->text_file) 
    {
        fclose(tree->index_file);
        fclose(tree->data_file);
        free(tree);
        return NULL;
    }
    
    fprintf(tree->text_file, "\n");
    fprintf(tree->text_file, "   Sistema de Locacao de Veiculos\n");
    fprintf(tree->text_file, "\n\n");
    fflush(tree->text_file);
    
    tree->root_rrn = -1;
    tree->next_rrn = 0;
    tree->page_queue = create_queue();
    
    fwrite(&tree->root_rrn, sizeof(int), 1, tree->index_file);
    fwrite(&tree->next_rrn, sizeof(int), 1, tree->index_file);
    fflush(tree->index_file);
    
    printf("Sistema criado. (M=%d, Cache=%d paginas)\n", M, P);
    
    load_data_bt(tree);
    
    return tree;
}

BTree* load_bt(const char *index_file, const char *data_file, const char *text_file) 
{
    BTree *tree = (BTree*)malloc(sizeof(BTree));
    strcpy(tree->index_filename, index_file);
    strcpy(tree->data_filename, data_file);
    strcpy(tree->text_filename, text_file);
    
    tree->index_file = fopen(index_file, "rb+");
    if (!tree->index_file) 
    {
        free(tree);
        return NULL;
    }
    
    tree->data_file = fopen(data_file, "rb+");

    if (!tree->data_file) 
    {
        fclose(tree->index_file);
        free(tree);
        return NULL;
    }
    
    tree->text_file = fopen(text_file, "a");

    if (!tree->text_file) 
    {
        fclose(tree->index_file);
        fclose(tree->data_file);
        free(tree);
        return NULL;
    }
    
    fread(&tree->root_rrn, sizeof(int), 1, tree->index_file);
    fread(&tree->next_rrn, sizeof(int), 1, tree->index_file);
    tree->page_queue = create_queue();
    
    printf("Sistema carregado. (Raiz RNN=%d)\n", tree->root_rrn);
    return tree;
}

void close_bt(BTree *tree) 
{
    if (tree) 
    {
        PageQueueNode *current = tree->page_queue->front;
        while (current != NULL) 
        {
            if (current->page->modified) 
                write_node(tree, current->page, current->rrn);

            current = current->next;
        }
        
        if (tree->index_file) 
        {
            fseek(tree->index_file, 0, SEEK_SET);
            fwrite(&tree->root_rrn, sizeof(int), 1, tree->index_file);
            fwrite(&tree->next_rrn, sizeof(int), 1, tree->index_file);
            fclose(tree->index_file);
        }
        
        if (tree->data_file) 
            fclose(tree->data_file);
        
        if (tree->text_file) 
            fclose(tree->text_file);
        
        free_queue(tree->page_queue);
        free(tree);
        printf("Sistema fechado\n");
    }
}