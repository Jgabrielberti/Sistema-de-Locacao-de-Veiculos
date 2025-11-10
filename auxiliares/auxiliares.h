#ifndef PROJETO_ED2_AUXILIARES_H
#define PROJETO_ED2_AUXILIARES_H

#include "../estruturas.h"

// auxiliares
void limpar_buffer();
void normalizar_placa(char *placa); 

// Funcoes de arquivo texto
void append_veiculo(struct BTree *tree, Veiculo *veiculo, int rrn);
void rebuild_filetxt(struct BTree *tree);

#endif