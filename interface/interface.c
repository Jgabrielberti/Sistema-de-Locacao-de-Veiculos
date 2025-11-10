#include "interface.h"
#include "../auxiliares/auxiliares.c"
#include "../arvoreB/arvoreB.c"
#include "../fila/fila.c"
#include "../veiculos/operacoes_veiculos.c"

void menu(BTree *tree) 
{
    int opcao;
    char buffer[100];
    
    do 
    {
        printf("\nSistema de Locacao de Veiculos\n\n");
        printf("1. Inserir veiculo\n");
        printf("2. Buscar veiculo por placa\n");
        printf("3. Remover veiculo\n");
        printf("4. Imprimir arvore e cache\n");
        printf("5. Reconstruir arquivo texto\n");
        printf("0. Sair\n");

        printf("Escolha: ");
        
        scanf("%d", &opcao);
        
        if (strchr(buffer, '\n') == NULL) 
            limpar_buffer();
        
        
        switch(opcao) 
        {
            case 1: 
            {
                Veiculo veiculo;
                memset(&veiculo, 0, sizeof(Veiculo));
    
                printf("\nCadastro de Veiculo\n\n");
                printf("Placa: ");
                scanf("%s", &veiculo.placa);
                limpar_buffer();
                printf("\nModelo: ");
                scanf("%s", &veiculo.modelo);
                limpar_buffer();
                printf("\nMarca: ");
                scanf("%s", &veiculo.marca);
                limpar_buffer();
                printf("\nAno: ");
                scanf("%d", &veiculo.ano);
                limpar_buffer();
                printf("\nCategoria: ");
                scanf("%s", &veiculo.categoria);
                limpar_buffer();
                printf("\nQuilometragem: ");
                scanf("%d", &veiculo.quilometragem);
                limpar_buffer();
                printf("\nStatus: ");
                scanf("%s", &veiculo.status);
                limpar_buffer();

                int rrn = insert_veiculo(tree, &veiculo);
                insert_bt(tree, veiculo.placa, rrn);
                printf("Veiculo inserido com sucesso\n");
                break;
            }
            
            case 2: 
            {
                char placa[10];
                printf("\nPlaca: ");
                scanf("%s", &placa);
                limpar_buffer();
                search_bt(tree, placa);
                break;
            }
            
            case 3: 
            {
                char placa[10];
                printf("\nPlaca: ");
                scanf("%s", &placa);
                limpar_buffer();
                remove_bt(tree, placa);
                printf("Veiculo Removido");
                break;
            }
            
            case 4:
            {
                print_bt(tree);
                break;
            }
                
            case 5:
            {
                printf("Reconstruindo arquivo texto\n");
                rebuild_filetxt(tree);
                printf("Arquivo veiculos.txt atualizado\n");
                break;
            }
                
            case 0:
            {
                printf("Encerrando\n");
                break;
            }
                
            default:
            {
                printf("Opcao invalida\n");
            }
        }
    } while(opcao != 0);
}

int main() 
{
    BTree *tree = NULL;
    
    tree = create_bt("btree_M.idx", "veiculos.dat", "veiculos.txt");

    if (tree) 
    {
        menu(tree);
        close_bt(tree);
    }
    
    return 0;
}