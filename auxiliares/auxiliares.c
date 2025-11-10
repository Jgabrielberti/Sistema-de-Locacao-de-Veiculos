#include "auxiliares.h"

// Funcoes auxiliares de entrada/saida 

void limpar_buffer() 
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void normalizar_placa(char *placa) 
{
    int len = strlen(placa);

    while (len > 0 && (placa[len-1] == ' ' || placa[len-1] == '\n' || placa[len-1] == '\r')) 
    {
        placa[len-1] = '\0';
        len--;
    }
    
    int start = 0;

    while (placa[start] == ' ') 
    {
        start++;
    }
    if (start > 0) 
        memmove(placa, placa + start, strlen(placa + start) + 1);
    
    for (int i = 0; placa[i] != '\0'; i++) 
    {
        if (placa[i] >= 'a' && placa[i] <= 'z') 
            placa[i] = placa[i] - 'a' + 'A';
    }
}

// Funcoes de arquivo de texto

void append_veiculo(BTree *tree, Veiculo *veiculo, int rrn) 
{
    fprintf(tree->text_file, "----------------------------------------\n");
    fprintf(tree->text_file, "RNN: %d\n", rrn);
    fprintf(tree->text_file, "Placa: %s\n", veiculo->placa);
    fprintf(tree->text_file, "Modelo: %s\n", veiculo->modelo);
    fprintf(tree->text_file, "Marca: %s\n", veiculo->marca);
    fprintf(tree->text_file, "Ano: %d\n", veiculo->ano);
    fprintf(tree->text_file, "Categoria: %s\n", veiculo->categoria);
    fprintf(tree->text_file, "Quilometragem: %d km\n", veiculo->quilometragem);
    fprintf(tree->text_file, "Status: %s\n", veiculo->status);
    fprintf(tree->text_file, "----------------------------------------\n\n");
    fflush(tree->text_file);
}

void rebuild_filetxt(BTree *tree) 
{
    fclose(tree->text_file);
    tree->text_file = fopen(tree->text_filename, "w");
    
    fprintf(tree->text_file, "----------------------------------------\n");
    fprintf(tree->text_file, "   SISTEMA DE LOCACAO DE VEICULOS\n");
    fprintf(tree->text_file, "----------------------------------------\n\n");
    
    fseek(tree->data_file, 0, SEEK_END);
    long file_size = ftell(tree->data_file);
    int num_records = file_size / sizeof(Veiculo);
    
    for (int i = 0; i < num_records; i++) 
    {
        Veiculo veiculo;

        if (read_veiculo(tree, i, &veiculo)) 
        {
            if (strcmp(veiculo.status, "*REMOVIDO*") != 0) 
                append_veiculo(tree, &veiculo, i);
        }
    }
    
    fflush(tree->text_file);
}