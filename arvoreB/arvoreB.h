#ifndef PROJETO_ED2_ARVOREB_H
#define PROJETO_ED2_ARVOREB_H

#include "../estruturas.h"
#include "../fila/fila.h"

BTree* create_bt(const char *index_file, const char *data_file, const char *text_file);

BTree* load_bt(const char *index_file, const char *data_file, const char *text_file);

void close_bt(BTree *tree);

BTreeNode* read_node(BTree *tree, int rrn);

void write_node(BTree *tree, BTreeNode *node, int rrn);

int allocate_node(BTree *tree);

void insert_bt(BTree *tree, const char *placa, int data_rrn);
void insert_recursive(BTree *tree, BTreeNode *node, int node_rrn, const char *placa, int data_rrn);

void split_child(BTree *tree, BTreeNode *parent, int parent_rrn, int child_index);

void search_bt(BTree *tree, const char *placa);
int search_recursive_bt(BTree *tree, int node_rrn, const char *placa);

bool remove_bt(BTree *tree, const char *placa);

void print_bt(BTree *tree);
void print_node_bt(BTree *tree, int rrn, int level);

void load_data_bt(BTree *tree);

#endif