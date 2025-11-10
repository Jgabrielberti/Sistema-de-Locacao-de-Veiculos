#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "operacoes_veiculos.h"


int insert_veiculo(BTree *tree, Veiculo *veiculo) 
{
    fseek(tree->data_file, 0, SEEK_END);
    long pos = ftell(tree->data_file);
    int rrn = pos / sizeof(Veiculo);
    fwrite(veiculo, sizeof(Veiculo), 1, tree->data_file);
    fflush(tree->data_file);
    append_veiculo(tree, veiculo, rrn);
    return rrn;
}

bool read_veiculo(BTree *tree, int rrn, Veiculo *veiculo) 
{
    long offset = rrn * sizeof(Veiculo);
    fseek(tree->data_file, offset, SEEK_SET);
    size_t read = fread(veiculo, sizeof(Veiculo), 1, tree->data_file);
    return read == 1;
}

void mark_removed(BTree *tree, int rrn) 
{
    Veiculo veiculo;

    if (read_veiculo(tree, rrn, &veiculo)) 
    {
        strcpy(veiculo.status, "Removido");
        long offset = rrn * sizeof(Veiculo);
        fseek(tree->data_file, offset, SEEK_SET);
        fwrite(&veiculo, sizeof(Veiculo), 1, tree->data_file);
        fflush(tree->data_file);
    }
}

void print_veiculo(Veiculo *veiculo) 
{
    printf("\nDados do Veiculo\n\n");
    printf("Placa: %s\n", veiculo->placa);
    printf("Modelo: %s\n", veiculo->modelo);
    printf("Marca: %s\n", veiculo->marca);
    printf("Ano: %d\n", veiculo->ano);
    printf("Categoria: %s\n", veiculo->categoria);
    printf("Quilometragem: %d km\n", veiculo->quilometragem);
    printf("Status: %s\n", veiculo->status);
    printf("\n\n");
}