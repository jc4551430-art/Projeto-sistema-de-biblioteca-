// Bibliotecas usadas no programa
#include <stdio.h>
#include <string.h>

#define TAMANHO_ACERVO 20  // Limite máximo de livros no acervo

// Estrutura que representa cada livro da biblioteca
typedef struct {
    int codigo;         // Número identificador único
    char titulo[50];    // Nome completo do livro
    char autor[30];     // Nome do autor
    char area[30];      // Gênero 
    int ano;            // Ano de lançamento
    char editora[30];   // Nome da editora
} Livro;

// Prototipo das funções
void cadastrarLivros(Livro acervo[], int posicao);
void imprimirLivros(Livro acervo[], int qtdLivros);
void pesquisarLivro(Livro acervo[], int qtdLivros, int cod);
void ordenarLivros(Livro acervo[], int qtdLivros);
void mostrarMenu();

int main() {
    Livro acervoBiblioteca[TAMANHO_ACERVO];  // Vetor principal com todos os livros
    int totalLivros = 0;                     // Quantidade atual de livros
    int opcao;                               // Escolha do usuário no menu

    // Loop principal
    do {
        mostrarMenu();  // Mostra as opções disponíveis
        printf("Escolha uma opcao (1-5): ");
        scanf("%d", &opcao);
        fflush(stdin);  // Limpa o buffer do teclado

        // Switch case controla todas as funcionalidades
        switch(opcao) {
            case 1:  // Opção de cadastro
                if(totalLivros < TAMANHO_ACERVO) {
                    cadastrarLivros(acervoBiblioteca, totalLivros);
                    totalLivros++;  // Avança para próxima posição livre
                    printf("Livro cadastrado ok\n");
                } else {
                    printf("Acervo cheio\n");
                }
                break;
                
            case 2:  // Listagem completa
                imprimirLivros(acervoBiblioteca, totalLivros);
                break;
                
            case 3:  // Consulta por código
                pesquisarLivro(acervoBiblioteca, totalLivros, 0);
                break;
                
            case 4:  // Ordenação cronológica
                ordenarLivros(acervoBiblioteca, totalLivros);
                break;
                
            case 5:  // Finalização do programa
                printf("Saindo...\n");
                break;
                
            default:  // Opção inválida
                printf("Opcao errada\n");
        }
        printf("\n------------\n");  // Separador visual
    } while(opcao != 5);

    return 0;  // Programa executado com sucesso
}

// Função responsável por mostrar o menu principal
void mostrarMenu() {
    printf("\n=== BIBLIOTECA ===\n");
    printf("1 - Cadastrar livro\n");
    printf("2 - Listar todos\n");
    printf("3 - Buscar por codigo\n");
    printf("4 - Ordenar por ano\n");
    printf("5 - Sair\n");
}

// Função que coleta todos os dados de um novo livro
void cadastrarLivros(Livro acervo[], int pos) {
    printf("\nCadastro:\n");
    acervo[pos].codigo = pos + 1;  // Gera código sequencial automático
    printf("Codigo: %d\n", acervo[pos].codigo);
    
    printf("Titulo: ");
    scanf(" %[^\n]", acervo[pos].titulo);  // Lê string com espaços
    fflush(stdin);
    
    printf("Autor: ");
    scanf(" %[^\n]", acervo[pos].autor);
    fflush(stdin);
    
    printf("Area: ");
    scanf(" %[^\n]", acervo[pos].area);
    fflush(stdin);
    
    printf("Ano: ");
    scanf("%d", &acervo[pos].ano);
    fflush(stdin);
    
    printf("Editora: ");
    scanf(" %[^\n]", acervo[pos].editora);
    fflush(stdin);
}

// Função que exibe todos os livros cadastrados
void imprimirLivros(Livro acervo[], int total) {
    if(total == 0) {  // Verifica se há livros para mostrar
        printf("Nada cadastrado para listar.\n");
        return;
    }
    
    printf("\nLivros:\n");
    for(int i = 0; i < total; i++) {  // Percorre posição por posição
        printf("\nLivro %d\n", i+1);
        printf("Código: %d\n", acervo[i].codigo);
        printf("Titulo: %s\n", acervo[i].titulo);
        printf("Autor: %s\n", acervo[i].autor);
        printf("Area: %s\n", acervo[i].area);
        printf("Ano: %d\n", acervo[i].ano);
        printf("Editora: %s\n", acervo[i].editora);
    }
}

// Função de busca linear por código do livro
void pesquisarLivro(Livro acervo[], int total, int codBusca) {
    if(total == 0) {  // Validação de acervo vazio
        printf("Cadastre algo antes de fazer a busca\n");
        return;
    }
    
    printf("Codigo: ");
    scanf("%d", &codBusca);
    fflush(stdin);
    
    int i = 0;        // Contador da busca
    int achou = 0;    // Flag para controlar resultado
    
    // While faz busca sequencial até encontrar ou acabar lista
    while(i < total && achou == 0) {
        if(acervo[i].codigo == codBusca) {
            printf("\nEncontrado:\n");
            printf("Cod %d: %s\n", acervo[i].codigo, acervo[i].titulo);
            printf("%s - %s (%d) %s\n", acervo[i].autor, 
                   acervo[i].area, acervo[i].ano, acervo[i].editora);
            achou = 1;  // Marca como encontrado
        }
        i++;  // Próxima posição do acervo
    }
    
    if(achou == 0) {
        printf("Nao achou\n");
    }
}

// Algoritmo Bubble Sort para ordenar por ano
void ordenarLivros(Livro acervo[], int total) {
    if(total < 2) {  // Não ordena menos de 2 elementos
        printf("Não é possivel ordenar, poucos livros cadastrados\n");
        return;
    }
    
    printf("Ordenando...\n");
    
    // Primeiro for: controla número de passadas
    for(int i = 0; i < total-1; i++) {
        // Segundo for: compara elementos adjacentes
        for(int j = 0; j < total-i-1; j++) {
            if(acervo[j].ano > acervo[j+1].ano) {  // Se estiver fora de ordem
                Livro temp = acervo[j];            // Armazena temporariamente
                acervo[j] = acervo[j+1];
                acervo[j+1] = temp;                // Troca posições
            }
        }
    }
    printf("Ordenado\n");
}