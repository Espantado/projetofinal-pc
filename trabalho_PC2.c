#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LIVROS 100
#define MAX_EMPRESTIMOS 100
#define ARQUIVO_LIVROS "acervo.txt"

typedef struct {
    int codigo;
    char titulo[100];
    char autor[100];
    int ano;
    int disponivel; // 1 = Disponível, 0 = Emprestado
} Livro;

typedef struct {
    int codigoLivro;
    char nomeLeitor[100];
    char data[11]; // Formato DD/MM/AAAA
} Emprestimo;

// ===== FUNÇÃO PRINCIPAL =====
int main() {
    // A main fica no topo do arquivo, então os protótipos das funções que ela
    // chama precisam ser declarados antes de usar. Deixei aqui dentro mesmo.
    void salvarAcervo(Livro livros[], int totalLivros);
    void carregarAcervo(Livro livros[], int *totalLivros);
    void cadastrarLivro(Livro livros[], int *totalLivros);
    void listarLivros(Livro livros[], int totalLivros);
    void buscarLivro(Livro livros[], int totalLivros);
    void removerLivro(Livro livros[], int *totalLivros);
    void realizarEmprestimo(Livro livros[], int totalLivros, Emprestimo emprestimos[], int *totalEmprestimos);
    void realizarDevolucao(Livro livros[], int totalLivros, Emprestimo emprestimos[], int *totalEmprestimos);
    void listarDisponiveisEmprestados(Livro livros[], int totalLivros);
    Livro livros[MAX_LIVROS];
    Emprestimo emprestimos[MAX_EMPRESTIMOS];
    int totalLivros = 0;
    int totalEmprestimos = 0;
    int opcao;

    // Antes de mostrar o menu, puxa o que foi salvo na última vez
    carregarAcervo(livros, &totalLivros);
    do {
        printf("\n==============================\n    SISTEMA DE BIBLIOTECA     \n==============================\n");
        printf("1. Cadastrar Livro\n");
        printf("2. Listar Livros\n");
        printf("3. Buscar Livro\n");
        printf("4. Remover Livro\n");
        printf("5. Registrar Empréstimo\n");
        printf("6. Registrar Devolução\n");
        printf("7. Listar Disponíveis e Emprestados\n");
        printf("0. Sair\n");
        printf("Escolha uma opção: ");
        scanf("%d", &opcao);
        switch (opcao) {
            case 1: cadastrarLivro(livros, &totalLivros); break;
            case 2: listarLivros(livros, totalLivros); break;
            case 3: buscarLivro(livros, totalLivros); break;
            case 4: removerLivro(livros, &totalLivros); break;
            case 5: realizarEmprestimo(livros, totalLivros, emprestimos, &totalEmprestimos); break;
            case 6: realizarDevolucao(livros, totalLivros, emprestimos, &totalEmprestimos); break;
            case 7: listarDisponiveisEmprestados(livros, totalLivros); break;
            case 0:
                printf("\nSalvando dados e encerrando o programa...\n");
                salvarAcervo(livros, totalLivros);
                break;
            default:
                printf("\n[Erro] Opção inválida! Tente novamente.\n");
        }
    } while (opcao != 0);
    return 0;
}

// ===== FUNÇÕES AUXILIARES =====

// Depois de um scanf sobra o '\n' no teclado. Se eu não tirar,
// o próximo fgets lê essa linha vazia e pula a pergunta.
void limparBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// Mesma ideia, mas lendo do arquivo (usada no carregamento do acervo).
// Usar getchar() ali travava o programa esperando eu digitar algo.
void limparBufferArquivo(FILE *file) {
    int c;
    while ((c = fgetc(file)) != '\n' && c != EOF);
}

// Procura o livro pelo código e devolve a posição no vetor (ou -1 se não achar).
// Várias funções precisavam desse mesmo laço, então ficou aqui.
int buscarIndice(Livro livros[], int totalLivros, int codigo) {
    for (int i = 0; i < totalLivros; i++) {
        if (livros[i].codigo == codigo) {
            return i;
        }
    }
    return -1;
}

void imprimirLivro(Livro livro) {
    printf("Código: %d | Título: %s | Autor: %s | Ano: %d | Status: %s\n",
           livro.codigo, livro.titulo, livro.autor, livro.ano,
           livro.disponivel ? "Disponível" : "Emprestado");
}

// ===== ARQUIVO =====

// Formato do arquivo: primeiro a quantidade de livros e depois,
// para cada livro, um campo por linha (fica fácil de ler na hora de carregar).
void salvarAcervo(Livro livros[], int totalLivros) {
    FILE *file = fopen(ARQUIVO_LIVROS, "w");
    if (file == NULL) {
        printf("\nErro ao abrir o arquivo para salvamento!\n");
        return;
    }
    fprintf(file, "%d\n", totalLivros);
    for (int i = 0; i < totalLivros; i++) {
        fprintf(file, "%d\n%s\n%s\n%d\n%d\n", livros[i].codigo, livros[i].titulo,
                livros[i].autor, livros[i].ano, livros[i].disponivel);
    }
    fclose(file);
}

void carregarAcervo(Livro livros[], int *totalLivros) {
    FILE *file = fopen(ARQUIVO_LIVROS, "r");
    if (file == NULL) {
        // primeira vez rodando: ainda não existe arquivo, começa vazio
        *totalLivros = 0;
        return;
    }
    fscanf(file, "%d", totalLivros);
    limparBufferArquivo(file);
    for (int i = 0; i < *totalLivros; i++) {
        fscanf(file, "%d", &livros[i].codigo);
        limparBufferArquivo(file);
        // título e autor têm espaço, por isso fgets e não fscanf
        fgets(livros[i].titulo, sizeof(livros[i].titulo), file);
        livros[i].titulo[strcspn(livros[i].titulo, "\n")] = '\0';
        fgets(livros[i].autor, sizeof(livros[i].autor), file);
        livros[i].autor[strcspn(livros[i].autor, "\n")] = '\0';
        fscanf(file, "%d", &livros[i].ano);
        fscanf(file, "%d", &livros[i].disponivel);
        limparBufferArquivo(file);
    }
    fclose(file);
}

// ===== FUNCIONALIDADES DO MENU =====

void cadastrarLivro(Livro livros[], int *totalLivros) {
    if (*totalLivros >= MAX_LIVROS) {
        printf("\n[Erro] Acervo cheio! Não é possível cadastrar mais livros.\n");
        return;
    }
    Livro novo;
    printf("\n--- Cadastrar Novo Livro ---\n");
    printf("Código do livro: ");
    scanf("%d", &novo.codigo);
    // não deixa dois livros com o mesmo código
    if (buscarIndice(livros, *totalLivros, novo.codigo) != -1) {
        printf("[Erro] Já existe um livro cadastrado com este código!\n");
        return;
    }
    limparBuffer();
    printf("Título: ");
    fgets(novo.titulo, sizeof(novo.titulo), stdin);
    novo.titulo[strcspn(novo.titulo, "\n")] = '\0'; // tira o \n que o fgets guarda
    printf("Autor: ");
    fgets(novo.autor, sizeof(novo.autor), stdin);
    novo.autor[strcspn(novo.autor, "\n")] = '\0';
    printf("Ano de publicação: ");
    scanf("%d", &novo.ano);
    novo.disponivel = 1; // livro novo sempre entra disponível
    livros[*totalLivros] = novo;
    (*totalLivros)++;
    salvarAcervo(livros, *totalLivros);
    printf("\nLivro cadastrado com sucesso!\n");
}

void listarLivros(Livro livros[], int totalLivros) {
    if (totalLivros == 0) {
        printf("\nO acervo está vazio.\n");
        return;
    }
    printf("\n--- Lista Completa de Livros ---\n");
    for (int i = 0; i < totalLivros; i++) {
        imprimirLivro(livros[i]);
    }
}

void buscarLivro(Livro livros[], int totalLivros) {
    if (totalLivros == 0) {
        printf("\nO acervo está vazio.\n");
        return;
    }
    int opcao;
    char termo[100];
    printf("\n--- Buscar Livro ---\n");
    printf("1. Buscar por Título\n");
    printf("2. Buscar por Autor\n");
    printf("Escolha uma opção: ");
    scanf("%d", &opcao);
    limparBuffer();
    printf("Digite o termo de busca: ");
    fgets(termo, sizeof(termo), stdin);
    termo[strcspn(termo, "\n")] = '\0';
    int encontrados = 0;
    printf("\n--- Resultados da Busca ---\n");
    for (int i = 0; i < totalLivros; i++) {
        // strstr acha o termo em qualquer parte do texto, não só no começo
        if ((opcao == 1 && strstr(livros[i].titulo, termo) != NULL) ||
            (opcao == 2 && strstr(livros[i].autor, termo) != NULL)) {
            imprimirLivro(livros[i]);
            encontrados++;
        }
    }
    if (encontrados == 0) {
        printf("Nenhum livro encontrado com esse termo.\n");
    }
}

void removerLivro(Livro livros[], int *totalLivros) {
    if (*totalLivros == 0) {
        printf("\nO acervo está vazio.\n");
        return;
    }
    int codigo;
    printf("\n--- Remover Livro ---\n");
    printf("Digite o código do livro que deseja remover: ");
    scanf("%d", &codigo);
    int indice = buscarIndice(livros, *totalLivros, codigo);
    if (indice == -1) {
        printf("[Erro] Código de livro inexistente!\n");
        return;
    }

    // puxa os livros seguintes uma posição para trás, cobrindo o que saiu
    for (int i = indice; i < *totalLivros - 1; i++) {
        livros[i] = livros[i + 1];
    }
    (*totalLivros)--;
    salvarAcervo(livros, *totalLivros);
    printf("\nLivro removido com sucesso!\n");
}

void realizarEmprestimo(Livro livros[], int totalLivros, Emprestimo emprestimos[], int *totalEmprestimos) {
    int codigo;
    printf("\n--- Registrar Empréstimo ---\n");
    printf("Digite o código do livro: ");
    scanf("%d", &codigo);
    int indiceLivro = buscarIndice(livros, totalLivros, codigo);
    if (indiceLivro == -1) {
        printf("[Erro] Código de livro inexistente!\n");
        return;
    }
    if (livros[indiceLivro].disponivel == 0) {
        printf("[Erro] Este livro já está emprestado!\n");
        return;
    }
    if (*totalEmprestimos >= MAX_EMPRESTIMOS) {
        printf("[Erro] Histórico de empréstimos cheio!\n");
        return;
    }
    limparBuffer();
    Emprestimo novo;
    novo.codigoLivro = codigo;
    printf("Nome do leitor: ");
    fgets(novo.nomeLeitor, sizeof(novo.nomeLeitor), stdin);
    novo.nomeLeitor[strcspn(novo.nomeLeitor, "\n")] = '\0';
    printf("Data do empréstimo (DD/MM/AAAA): ");
    fgets(novo.data, sizeof(novo.data), stdin);
    novo.data[strcspn(novo.data, "\n")] = '\0';
    livros[indiceLivro].disponivel = 0;
    emprestimos[*totalEmprestimos] = novo;
    (*totalEmprestimos)++;
    salvarAcervo(livros, totalLivros);
    printf("\nEmpréstimo registrado com sucesso!\n");
}

void realizarDevolucao(Livro livros[], int totalLivros, Emprestimo emprestimos[], int *totalEmprestimos) {
    int codigo;
    printf("\n--- Registrar Devolução ---\n");
    printf("Digite o código do livro a ser devolvido: ");
    scanf("%d", &codigo);
    int indiceLivro = buscarIndice(livros, totalLivros, codigo);
    if (indiceLivro == -1) {
        printf("[Erro] Código de livro inexistente!\n");
        return;
    }
    if (livros[indiceLivro].disponivel == 1) {
        printf("[Erro] Este livro não consta como emprestado!\n");
        return;
    }
    livros[indiceLivro].disponivel = 1;

    // tira o registro do empréstimo da lista, puxando os seguintes pra trás
    for (int i = 0; i < *totalEmprestimos; i++) {
        if (emprestimos[i].codigoLivro == codigo) {
            for (int j = i; j < *totalEmprestimos - 1; j++) {
                emprestimos[j] = emprestimos[j + 1];
            }
            (*totalEmprestimos)--;
            break;
        }
    }
    salvarAcervo(livros, totalLivros);
    printf("\nDevolução registrada com sucesso!\n");
}

void listarDisponiveisEmprestados(Livro livros[], int totalLivros) {
    if (totalLivros == 0) {
        printf("\nO acervo está vazio.\n");
        return;
    }

    // percorro o acervo duas vezes: uma para os disponíveis, outra para os emprestados
    printf("\n=== Livros Disponíveis ===\n");
    int dispCount = 0;
    for (int i = 0; i < totalLivros; i++) {
        if (livros[i].disponivel == 1) {
            printf("Código: %d | Título: %s | Autor: %s\n", livros[i].codigo, livros[i].titulo, livros[i].autor);
            dispCount++;
        }
    }
    if (dispCount == 0) printf("Nenhum livro disponível no momento.\n");
    printf("\n=== Livros Emprestados ===\n");
    int empCount = 0;
    for (int i = 0; i < totalLivros; i++) {
        if (livros[i].disponivel == 0) {
            printf("Código: %d | Título: %s | Autor: %s\n", livros[i].codigo, livros[i].titulo, livros[i].autor);
            empCount++;
        }
    }
    if (empCount == 0) printf("Nenhum livro emprestado no momento.\n");
}
