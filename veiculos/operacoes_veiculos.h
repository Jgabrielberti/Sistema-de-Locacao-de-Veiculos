#ifndef PROJETO_ED2_OPERACOES_VEICULOS_H
#define PROJETO_ED2_OPERACOES_VEICULOS_H

#include "../interface/interface.h"
#include "../estruturas.h"
#include "../fila/fila.h"
#include "../auxiliares/auxiliares.h"

int insert_veiculo(struct BTree *tree, Veiculo *veiculo);
bool read_veiculo(struct BTree *tree, int rrn, Veiculo *veiculo);
void mark_removed(struct BTree *tree, int rrn);
void print_veiculo(Veiculo *veiculo);

#endif