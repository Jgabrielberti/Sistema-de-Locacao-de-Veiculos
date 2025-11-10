#include "fila.h"

/* 
Cria uma nova fila (PageQueue).
Aloca memória, inicializa os ponteiros front e rear como NULL e o tamanho (size) como 0.
Retorna o ponteiro para a nova fila.
*/
PageQueue* create_queue() 
{
    PageQueue *queue = (PageQueue*)malloc(sizeof(PageQueue));

    queue->front = NULL;
    queue->rear = NULL;
    queue->size = 0;
    return queue;
}

/*
Libera toda a memória associada à fila.
Percorre todos os nós (PageQueueNode), libera a página associada a cada nó e depois o próprio nó, 
finalizando com a liberação da estrutura principal da fila.
*/
void free_queue(PageQueue *queue) 
{
    PageQueueNode *current = queue->front;

    while (current != NULL) 
    {
        PageQueueNode *temp = current;
        current = current->next;
        free(temp->page);
        free(temp);
    }
    free(queue);
}

/*
Verifica se a fila atingiu sua capacidade máxima.
Retorna true se o tamanho atual (size) for maior ou igual a P, e false caso contrário.
*/
bool queue_is_full(PageQueue *queue) 
{
    return queue->size >= P;
}

/*
Procura um nó na fila com o número relativo de registro (rrn) informado.
Se encontrar, retorna o ponteiro para o nó da árvore B (BTreeNode *page);
caso contrário, retorna NULL.
*/
BTreeNode* queue_find(PageQueue *queue, int rrn) 
{
    PageQueueNode *current = queue->front;

    while (current != NULL) 
    {
        if (current->rrn == rrn) 
            return current->page;

        current = current->next;
    }
    return NULL;
}

/*
Move um nó identificado pelo rrn para o final da fila.
É usada para atualizar a posição de um item recentemente acessado, seguindo a política de substituição LRU (Least Recently Used).
Se o item já estiver no fim ou não for encontrado, nada é feito.
*/
void queue_move_to_end(PageQueue *queue, int rrn) 
{
    if (queue->size <= 1) return;
    
    PageQueueNode *current = queue->front;
    PageQueueNode *prev = NULL;
    
    while (current != NULL && current->rrn != rrn) 
    {
        prev = current;
        current = current->next;
    }
    
    if (current == NULL || current == queue->rear)
        return;
    
    if (prev == NULL) 
        queue->front = current->next;

    else 
        prev->next = current->next;
    
    queue->rear->next = current;
    queue->rear = current;
    current->next = NULL;
}

/*
Remove o item menos recentemente usado (nó do início da fila).
Se a página estiver marcada como modificada (modified == true), ela é gravada no arquivo por meio de write_node().
Depois o nó e a página são liberados, e o tamanho da fila é decrementado.
*/
void queue_remove_lru(PageQueue *queue, BTree *tree) 
{
    if (queue->front == NULL) 
        return;
    
    PageQueueNode *lru = queue->front;
    
    if (lru->page->modified) 
        write_node(tree, lru->page, lru->rrn);
    
    queue->front = lru->next;
    
    if (queue->front == NULL) 
        queue->rear = NULL;
    
    free(lru->page);
    free(lru);
    queue->size--;
}

/*
Adiciona uma nova página ao final da fila.
Cria um novo nó, associa a página e o rrn, e atualiza os ponteiros rear e front.
Incrementa o tamanho da fila.
*/
void queue_add(PageQueue *queue, BTreeNode *page, int rrn) 
{
    PageQueueNode *new_node = (PageQueueNode*)malloc(sizeof(PageQueueNode));

    new_node->page = page;
    new_node->rrn = rrn;
    new_node->next = NULL;
    
    if (queue->rear == NULL) 
        queue->front = queue->rear = new_node;

    else 
    {
        queue->rear->next = new_node;
        queue->rear = new_node;
    }
    
    queue->size++;
}