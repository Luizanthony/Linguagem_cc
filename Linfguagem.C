#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Definição da constante para o nome do arquivo binário
#define NOME_ARQUIVO "dados_biblioteca.bin"
#define MAX_TITULO 100
#define MAX_AUTOR 100

// 1. Estrutura de Dados (struct)
// Representa um registro de Livro com pelo menos três tipos de dados diferentes:
typedef struct {
    int id_registro;
    char titulo[MAX_TITULO];
    char autor[MAX_AUTOR];
    float preco; // Exemplo de campo float
} Livro;

// Protótipos das Funções (Modularização)
void limpaBuffer(void);
long tamanho(FILE *arquivo);
void cadastrar(FILE *arquivo, long *num_registros);
void consultar(FILE *arquivo);
void menu(FILE *arquivo);

// ------------------------------------------------
// 7. Padronização de Nomenclatura e 3. Requisito Opcional (Bônus)
// Função auxiliar para limpar o buffer de entrada (stdin)
void limpaBuffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {}
}

// Função para leitura segura de string (Bônus)
// Garante que o caractere '\n' é removido
void ler_string_segura(char *str, int max_size) {
    if (fgets(str, max_size, stdin) != NULL) {
        // Remove o caractere de quebra de linha ('\n') se ele existir
        // usando a função strcspn()
        str[strcspn(str, "\n")] = 0;
    }
}

// ------------------------------------------------
// 2. Requisito Mínimo: tamanho()
// Calcula e retorna o número total de registros no arquivo.
long tamanho(FILE *arquivo) {
    if (arquivo == NULL) {
        printf("Erro: Arquivo não está aberto para calcular o tamanho.\n");
        return 0;
    }
    
    // Move o ponteiro para o final do arquivo (SEEK_END)
    fseek(arquivo, 0, SEEK_END);
    
    // ftell retorna a posição atual (tamanho total em bytes)
    long tamanho_em_bytes = ftell(arquivo);
    
    // Calcula o número total de registros
    // Se o arquivo estiver vazio, retorna 0.
    if (tamanho_em_bytes == 0) {
        return 0;
    }
    
    // Retorna para o início do arquivo para operações subsequentes
    rewind(arquivo); 
    
    return tamanho_em_bytes / sizeof(Livro);
}

// ------------------------------------------------
// 3. Requisito Mínimo: cadastrar()
// Lê os dados do usuário, preenche a struct e a salva no final do arquivo.
void cadastrar(FILE *arquivo, long *num_registros) {
    Livro novoLivro;
    
    // O ID do novo livro é o número total de registros + 1 (simulando um índice base 1)
    novoLivro.id_registro = *num_registros + 1;

    printf("\n--- Cadastrar Novo Livro ---\n");
    printf("ID do Registro: %d\n", novoLivro.id_registro);

    // Leitura segura de strings (Bônus)
    printf("Título: ");
    ler_string_segura(novoLivro.titulo, MAX_TITULO);

    printf("Autor: ");
    ler_string_segura(novoLivro.autor, MAX_AUTOR);

    printf("Preço (R$): ");
    // Lê o float
    if (scanf("%f", &novoLivro.preco) != 1) {
        printf("Entrada inválida. Cadastro cancelado.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer(); // Limpa o buffer após a leitura numérica

    // Posiciona o ponteiro no final do arquivo (fseek(SEEK_END))
    // O argumento offset é 0 para ir exatamente para o final.
    fseek(arquivo, 0, SEEK_END);

    // Salva a struct no final do arquivo (fwrite)
    if (fwrite(&novoLivro, sizeof(Livro), 1, arquivo) == 1) {
        printf("\n✅ Livro \"%s\" (ID: %d) cadastrado com sucesso!\n", novoLivro.titulo, novoLivro.id_registro);
        // Atualiza o contador de registros
        (*num_registros)++;
    } else {
        printf("\n❌ Erro ao salvar o registro no arquivo.\n");
    }
}

// ------------------------------------------------
// 4. Requisito Mínimo: consultar()
// Solicita o código (posição/índice) do registro e o exibe na tela.
void consultar(FILE *arquivo) {
    int id_busca;
    long num_registros = tamanho(arquivo);

    if (num_registros == 0) {
        printf("\nO arquivo está vazio. Não há livros para consultar.\n");
        return;
    }

    printf("\n--- Consultar Livro por ID ---\n");
    printf("Total de registros disponíveis: %ld\n", num_registros);
    printf("Digite o ID do registro (1 a %ld): ", num_registros);
    
    if (scanf("%d", &id_busca) != 1) {
        printf("Entrada inválida. Consulta cancelada.\n");
        limpaBuffer();
        return;
    }
    limpaBuffer(); // Limpa o buffer após a leitura numérica

    // Verifica se o ID é válido (entre 1 e o número de registros)
    if (id_busca < 1 || id_busca > num_registros) {
        printf("\n❌ ID inválido. Por favor, digite um ID entre 1 e %ld.\n", num_registros);
        return;
    }

    // Calcula o deslocamento (offset) em bytes a partir do início (SEEK_SET)
    // O índice binário é (id_busca - 1) * sizeof(Livro)
    long offset = (long)(id_busca - 1) * sizeof(Livro);

    // Posiciona o ponteiro no registro desejado (fseek(SEEK_SET))
    fseek(arquivo, offset, SEEK_SET);

    Livro livroConsultado;

    // Realiza a leitura do registro (fread)
    if (fread(&livroConsultado, sizeof(Livro), 1, arquivo) == 1) {
        printf("\n--- Detalhes do Livro ID %d ---\n", livroConsultado.id_registro);
        printf("Título: %s\n", livroConsultado.titulo);
        printf("Autor: %s\n", livroConsultado.autor);
        printf("Preço: R$ %.2f\n", livroConsultado.preco);
    } else {
        // Isso só deve ocorrer se houver um erro de leitura, não por ID inválido
        printf("\n❌ Erro de leitura ao tentar acessar o registro %d.\n", id_busca);
    }
}

// ------------------------------------------------
// Função para exibir o menu e gerenciar as chamadas
void menu(FILE *arquivo) {
    int opcao;
    long num_registros = tamanho(arquivo); // Inicializa o contador de registros

    do {
        printf("\n============================================\n");
        printf("  GERENCIADOR DE BIBLIOTECA \n");
        printf("============================================\n");
        printf("Total de Livros: %ld\n", num_registros);
        printf("1. Cadastrar Novo Livro\n");
        printf("2. Consultar Livro por ID\n");
        printf("0. Sair e Fechar Arquivo\n");
        printf("Escolha uma opção: ");

        if (scanf("%d", &opcao) != 1) {
            opcao = -1; // Força uma opção inválida em caso de erro de leitura
            limpaBuffer();
        } else {
            limpaBuffer(); // Limpa o buffer após a leitura numérica
        }

        switch (opcao) {
            case 1:
                cadastrar(arquivo, &num_registros);
                break;
            case 2:
                consultar(arquivo);
                break;
            case 0:
                printf("\nEncerrando o sistema. Dados salvos em %s.\n", NOME_ARQUIVO);
                break;
            default:
                printf("\nOpção inválida! Tente novamente.\n");
                break;
        }
    } while (opcao != 0);
}

// ------------------------------------------------
// Função principal
int main() {
    FILE *arquivo;

    // 2. Módulo de Arquivos: Abrir/Criar um arquivo binário (r+b)
    // Tenta abrir o arquivo para leitura e escrita binária (rb+).
    // Se o arquivo não existir, fopen com "rb+" retorna NULL.
    arquivo = fopen(NOME_ARQUIVO, "rb+");

    if (arquivo == NULL) {
        // Se a abertura falhar (arquivo não existe), tenta criar com (wb+).
        // Isso cria o arquivo e permite leitura/escrita.
        arquivo = fopen(NOME_ARQUIVO, "wb+");
        if (arquivo == NULL) {
            // Se mesmo a criação falhar, encerra o programa.
            fprintf(stderr, "Erro fatal: Não foi possível abrir ou criar o arquivo binário: %s\n", NOME_ARQUIVO);
            return 1;
        }
        printf("Arquivo binário \"%s\" criado com sucesso!\n", NOME_ARQUIVO);
    } else {
        printf("Arquivo binário \"%s\" aberto com sucesso.\n", NOME_ARQUIVO);
    }

    // Inicia o sistema
    menu(arquivo);

    // Fecha o arquivo ao sair do programa
    fclose(arquivo);
    return 0;
}