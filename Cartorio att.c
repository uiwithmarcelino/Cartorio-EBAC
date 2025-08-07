#include <stdio.h>  // biblioteca de comunicação com o usuário
#include <stdlib.h> // alocação de espaços de memória
#include <locale.h> // biblioteca de alocação de texto por região
#include <string.h> // biblioteca responsável por cuidar das strings

int registro() // responsável por cadastrar os usuários no sistema
{
    setlocale(LC_ALL, "Portuguese"); // definindo a linguagem
    
    // início da criação das variáveis/string
    char arquivo[40];
    char cpf[40];
    char nome[40];
    char sobrenome[40];
    char cargo[40];
    // final da criação das variáveis
    
    printf("\n=== CADASTRO DE USUÁRIO ===\n");
    printf("Digite o CPF a ser cadastrado: "); // coletando informação do usuário
    scanf("%s", cpf); // %s refere-se a string
    
    strcpy(arquivo, cpf); // responsável por copiar o valor das strings
    
    printf("Digite o nome a ser cadastrado: ");
    scanf("%s", nome);
    
    printf("Digite o sobrenome a ser cadastrado: ");
    scanf("%s", sobrenome);
    
    printf("Digite o cargo a ser cadastrado: ");
    scanf("%s", cargo);
    
    FILE *file; // cria o arquivo 
    file = fopen(arquivo, "w"); // cria o arquivo e o W significa escrever
    
    if(file == NULL) {
        printf("Erro ao criar o arquivo!\n");
        system("pause");
        return 0;
    }
    
    fprintf(file, "%s,%s,%s,%s", cpf, nome, sobrenome, cargo); // salva o valor da variável
    fclose(file); // fecha o arquivo
    
    printf("\nUsuário cadastrado com sucesso!\n");
    system("pause");
    return 1;
}

int consulta()
{
    setlocale(LC_ALL, "Portuguese"); // definindo a linguagem
    
    char cpf[40];
    char conteudo[200];
    
    printf("\n=== CONSULTA DE USUÁRIO ===\n");
    printf("Digite o CPF a ser consultado: ");
    scanf("%s", cpf);
    
    FILE *file;
    file = fopen(cpf, "r"); // abre o arquivo e o R significa ler
    
    if(file == NULL)
    {
        printf("Não foi possível abrir o arquivo, usuário não localizado!\n");
        system("pause");
        return 0;
    }
    
    printf("\nEssas são as informações do usuário:\n");
    while(fgets(conteudo, 200, file) != NULL)
    {
        printf("%s", conteudo);
    }
    printf("\n");
    
    fclose(file);
    system("pause");
    return 1;
}

int deletar()
{
    setlocale(LC_ALL, "Portuguese");
    
    char cpf[40];
    
    printf("\n=== DELETAR USUÁRIO ===\n");
    printf("Digite o CPF do usuário a ser deletado: ");
    scanf("%s", cpf);
    
    FILE *file;
    file = fopen(cpf, "r");
    
    if(file == NULL)
    {
        printf("O usuário não se encontra no sistema!\n");
        system("pause");
        return 0;
    }
    
    fclose(file);
    
    if(remove(cpf) == 0)
    {
        printf("Usuário deletado com sucesso!\n");
    }
    else
    {
        printf("Erro ao deletar o usuário!\n");
    }
    
    system("pause");
    return 1;
}

int main()
{
    int opcao = 0; // definindo as variáveis
    
    setlocale(LC_ALL, "Portuguese"); // definindo a linguagem
    
    printf("Bem-vindo ao Sistema do Cartório da EBAC!\n\n");
    
    while(1)
    {
        // MENU HORIZONTAL QUE FUNCIONA!
        printf("CARTÓRIO EBAC: [1]Registrar [2]Consultar [3]Deletar [4]SAIR -> ");
        scanf("%d", &opcao); // armazenando a escolha do usuário
        
        switch(opcao) // início da seleção do menu
        {
            case 1:
                registro(); // chamada de funções 
                break;
                
            case 2:
                consulta();
                break;
                
            case 3:
                deletar();
                break;
                
            case 4:
                printf("\nObrigado por utilizar o sistema do Cartório da EBAC!\n");
                return 0;
                
            default:
                printf("Essa opção não está disponível! Tente novamente.\n");
                break;
        }
    }
    
    return 0;
}
