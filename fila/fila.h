#ifndef PROJETO_ED2_FILA_VIRTUAL_H
#define PROJETO_ED2_FILA_VIRTUAL_H

#include "../estruturas.h"

PageQueue* create_queue();
void free_queue(PageQueue *queue);
bool queue_is_full(PageQueue *queue);
BTreeNode* queue_find(PageQueue *queue, int rrn);
void queue_move_to_end(PageQueue *queue, int rrn);
void queue_remove_lru(PageQueue *queue, struct BTree *tree);
void queue_add(PageQueue *queue, BTreeNode *page, int rrn);

#endif