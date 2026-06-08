#include <stdio.h>   // Inclui funcoes de entrada e saida: printf, scanf, fgets, getchar, fprintf, fopen, fclose.
#include <stdlib.h>  // Inclui funcoes de memoria dinamica: malloc/realloc/free e constantes uteis.
#include <string.h>  // Inclui funcoes para manipular strings: strcspn.

#define TITLE_SIZE 100          // Cria uma constante com o tamanho maximo do titulo da tarefa.
#define CATEGORY_SIZE 50        // Cria uma constante com o tamanho maximo da categoria da tarefa.
#define TASKS_FILE "tarefas.txt" // Cria uma constante com o nome do arquivo onde as tarefas ficam salvas.

// Define um novo tipo chamado Task, que representa uma tarefa.
typedef struct {
    int id;                         // Guarda o identificador unico da tarefa.
    char title[TITLE_SIZE];         // Guarda o titulo da tarefa como texto.
    char category[CATEGORY_SIZE];   // Guarda a categoria da tarefa como texto.
    int priority;                   // Guarda a prioridade: 1 = baixa, 2 = media, 3 = alta.
    int status;                     // Guarda o status: 0 = pendente, 1 = concluida.
} Task;                             // Da o nome Task para essa struct.

// Limpa o buffer do teclado depois de leituras com scanf.
void clearInputBuffer() {
    int character; // Variavel do tipo int porque getchar pode retornar EOF, que nao cabe sempre em char.

    // Chama getchar sem parametro; ela pega um caractere do stdin e salva em character.
    // O loop continua enquanto esse caractere nao for '\n' e tambem nao for EOF.
    while ((character = getchar()) != '\n' && character != EOF) {
        // Corpo vazio: a intencao e apenas consumir/descartar o que sobrou no buffer.
    }
}

// Imprime o menu principal na tela.
void printMenu() {
    printf("\n");                                         // Imprime uma linha em branco.
    printf("=====================================\n"); // Imprime a borda superior do menu.
    printf("              TODO CLI               \n"); // Imprime o titulo do programa.
    printf("=====================================\n"); // Imprime outra borda.
    printf("1. Adicionar tarefa\n");                    // Mostra a opcao 1 do menu.
    printf("2. Listar tarefas\n");                      // Mostra a opcao 2 do menu.
    printf("3. Marcar tarefa como concluida\n");        // Mostra a opcao 3 do menu.
    printf("4. Remover tarefa\n");                      // Mostra a opcao 4 do menu.
    printf("0. Sair\n");                                // Mostra a opcao 0 para sair.
    printf("-------------------------------------\n"); // Imprime uma linha separadora.
    printf("Escolha uma opcao: ");                      // Pede para o usuario digitar uma opcao.
}

// Calcula o proximo id olhando o maior id que ja existe no vetor de tarefas.
// Parametros:
// - tasks[]: vetor com as tarefas cadastradas.
// - taskCount: quantidade de tarefas dentro do vetor.
int getNextId(Task tasks[], int taskCount) {
    int highestId = 0; // Comeca assumindo que o maior id encontrado ainda e zero.
    int i;            // Variavel usada como contador no for.

    // Percorre todas as tarefas do indice 0 ate taskCount - 1.
    for (i = 0; i < taskCount; i++) {
        // Se o id da tarefa atual for maior que highestId, achamos um novo maior id.
        if (tasks[i].id > highestId) {
            highestId = tasks[i].id; // Atualiza highestId com o id da tarefa atual.
        }
    }

    return highestId + 1; // Retorna o proximo id disponivel.
}

// Adiciona uma nova tarefa usando realloc para aumentar o vetor dinamico.
// Parametros:
// - tasks[]: vetor atual de tarefas.
// - taskCount: ponteiro para a quantidade de tarefas, porque a funcao precisa alterar esse valor.
Task *addTask(Task tasks[], int *taskCount) {
    Task newTask;     // Cria uma variavel local para montar a nova tarefa.
    Task *temporary;  // Ponteiro temporario usado para receber o resultado do realloc com seguranca.

    // Chama getNextId passando o vetor tasks e o valor de *taskCount.
    // O retorno vira o id da nova tarefa.
    newTask.id = getNextId(tasks, *taskCount);

    printf("Titulo: "); // Pede o titulo da tarefa.

    // Chama fgets passando:
    // - newTask.title: onde o texto sera guardado.
    // - TITLE_SIZE: quantidade maxima de caracteres que podem ser lidos.
    // - stdin: entrada padrao, normalmente o teclado.
    fgets(newTask.title, TITLE_SIZE, stdin);

    // Chama strcspn passando:
    // - newTask.title: texto onde procurar.
    // - "\n": caractere que queremos encontrar.
    // O retorno e a posicao do '\n'; essa posicao recebe '\0' para remover o Enter da string.
    newTask.title[strcspn(newTask.title, "\n")] = '\0';

    printf("Categoria: "); // Pede a categoria da tarefa.

    // Le a categoria do teclado e salva em newTask.category.
    // Parametros: destino, tamanho maximo, entrada padrao.
    fgets(newTask.category, CATEGORY_SIZE, stdin);

    // Remove o '\n' final que fgets pode guardar na string da categoria.
    newTask.category[strcspn(newTask.category, "\n")] = '\0';

    printf("Prioridade (1 = baixa, 2 = media, 3 = alta): "); // Pede a prioridade.

    // Chama scanf passando:
    // - "%d": formato para ler um numero inteiro.
    // - &newTask.priority: endereco da variavel onde o numero sera salvo.
    scanf("%d", &newTask.priority);

    // Chama clearInputBuffer sem parametro para limpar o Enter/resto da linha deixado pelo scanf.
    clearInputBuffer();

    // Verifica se a prioridade digitada ficou fora do intervalo permitido.
    if (newTask.priority < 1 || newTask.priority > 3) {
        printf("Prioridade invalida. A tarefa sera cadastrada como baixa.\n"); // Avisa o usuario.
        newTask.priority = 1; // Corrige a prioridade para baixa.
    }

    newTask.status = 0; // Toda nova tarefa comeca como pendente.

    // Chama realloc passando:
    // - tasks: ponteiro atual do vetor.
    // - (*taskCount + 1) * sizeof(Task): novo tamanho em bytes para caber mais uma Task.
    temporary = realloc(tasks, (*taskCount + 1) * sizeof(Task));

    // Se realloc retornar NULL, a memoria nao foi alocada.
    if (temporary == NULL) {
        printf("Erro: nao foi possivel alocar memoria para a nova tarefa.\n"); // Mostra erro.
        return tasks; // Retorna o vetor antigo, sem perder os dados existentes.
    }

    tasks = temporary;          // Atualiza tasks para apontar para o bloco de memoria realocado.
    tasks[*taskCount] = newTask; // Salva a nova tarefa na ultima posicao disponivel do vetor.
    (*taskCount)++;             // Aumenta a quantidade de tarefas em 1.

    printf("Tarefa adicionada com sucesso!\n"); // Confirma para o usuario.

    return tasks; // Retorna o vetor atualizado, pois realloc pode mudar o endereco da memoria.
}

// Lista todas as tarefas cadastradas no vetor dinamico.
// Parametros:
// - tasks[]: vetor com as tarefas.
// - taskCount: quantidade de tarefas no vetor.
void listTasks(Task tasks[], int taskCount) {
    int i; // Contador usado para percorrer o vetor.

    // Se nao ha nenhuma tarefa, mostra mensagem e sai da funcao.
    if (taskCount == 0) {
        printf("\nNenhuma tarefa cadastrada.\n"); // Avisa que a lista esta vazia.
        return; // Encerra a funcao listTasks aqui.
    }

    printf("\n============= TAREFAS =============\n"); // Imprime o cabecalho da listagem.

    // Percorre todas as tarefas do vetor.
    for (i = 0; i < taskCount; i++) {
        printf("ID: %d\n", tasks[i].id);                 // Imprime o id da tarefa atual.
        printf("Titulo: %s\n", tasks[i].title);          // Imprime o titulo da tarefa atual.
        printf("Categoria: %s\n", tasks[i].category);    // Imprime a categoria da tarefa atual.

        // Imprime a prioridade como texto usando operador ternario:
        // se priority == 1, escreve "baixa";
        // senao, se priority == 2, escreve "media";
        // senao, escreve "alta".
        printf("Prioridade: %s\n", tasks[i].priority == 1 ? "baixa" : tasks[i].priority == 2 ? "media" : "alta");

        // Imprime o status como texto: concluida se status == 1, senao pendente.
        printf("Status: %s\n", tasks[i].status == 1 ? "concluida" : "pendente");

        printf("---------------------------------\n"); // Separa uma tarefa da outra.
    }
}

// Marca uma tarefa como finalizada procurando pelo id informado.
// Parametros:
// - tasks[]: vetor com as tarefas.
// - taskCount: quantidade de tarefas no vetor.
void completeTask(Task tasks[], int taskCount) {
    int id; // Guarda o id que o usuario quer concluir.
    int i;  // Contador usado para percorrer o vetor.

    printf("Digite o ID da tarefa que deseja concluir: "); // Pede o id.

    // Le um inteiro do teclado e salva dentro da variavel id.
    // O &id passa o endereco de memoria de id para o scanf poder alterar a variavel.
    scanf("%d", &id);

    // Limpa o restante da linha deixado pelo scanf.
    clearInputBuffer();

    // Percorre todas as tarefas buscando uma com id igual ao digitado.
    for (i = 0; i < taskCount; i++) {
        // Compara o id da tarefa atual com o id informado pelo usuario.
        if (tasks[i].id == id) {
            tasks[i].status = 1; // Altera o status da tarefa para concluida.
            printf("Tarefa marcada como concluida!\n"); // Confirma para o usuario.
            return; // Sai da funcao, porque a tarefa ja foi encontrada e alterada.
        }
    }

    printf("Tarefa com ID %d nao encontrada.\n", id); // Se chegou aqui, nenhum id bateu.
}

// Remove uma tarefa do vetor e usa realloc para diminuir a memoria usada.
// Parametros:
// - tasks[]: vetor atual de tarefas.
// - taskCount: ponteiro para a quantidade de tarefas, porque remover muda esse valor.
Task *removeTask(Task tasks[], int *taskCount) {
    int id;             // Guarda o id que o usuario quer remover.
    int position = -1;  // Guarda a posicao da tarefa no vetor; -1 significa "nao encontrada".
    int i;              // Contador usado nos loops.
    Task *temporary;    // Ponteiro temporario usado para receber o resultado do realloc.

    printf("Digite o ID da tarefa que deseja remover: "); // Pede o id.

    // Le o id digitado pelo usuario.
    // Parametros: "%d" para inteiro e &id para salvar na variavel id.
    scanf("%d", &id);

    // Limpa o Enter/resto da linha que ficou no buffer.
    clearInputBuffer();

    // Procura a tarefa com o id informado.
    for (i = 0; i < *taskCount; i++) {
        // Se o id da tarefa atual for igual ao id digitado, encontramos a tarefa.
        if (tasks[i].id == id) {
            position = i; // Guarda em qual indice do vetor a tarefa esta.
            break;        // Para o loop porque nao precisa continuar procurando.
        }
    }

    // Se position ainda e -1, nenhuma tarefa com esse id foi encontrada.
    if (position == -1) {
        printf("Tarefa com ID %d nao encontrada.\n", id); // Avisa o usuario.
        return tasks; // Retorna o vetor sem alteracao.
    }

    // Move as tarefas depois da removida uma posicao para a esquerda.
    for (i = position; i < *taskCount - 1; i++) {
        tasks[i] = tasks[i + 1]; // Copia a proxima tarefa para a posicao atual.
    }

    (*taskCount)--; // Diminui a quantidade de tarefas em 1.

    // Se nao sobrou nenhuma tarefa, libera toda a memoria do vetor.
    if (*taskCount == 0) {
        free(tasks); // Libera a memoria alocada para o vetor.
        printf("Tarefa removida com sucesso!\n"); // Confirma a remocao.
        return NULL; // Retorna NULL porque agora nao existe vetor alocado.
    }

    // Chama realloc para diminuir o tamanho do vetor para a nova quantidade de tarefas.
    // Parametros: vetor atual e novo tamanho em bytes.
    temporary = realloc(tasks, (*taskCount) * sizeof(Task));

    // Se realloc funcionou, atualiza tasks para o novo endereco.
    if (temporary != NULL) {
        tasks = temporary; // Usa o bloco realocado.
    }

    printf("Tarefa removida com sucesso!\n"); // Confirma a remocao.

    return tasks; // Retorna o vetor atualizado.
}

// Salva todas as tarefas no arquivo texto tarefas.txt.
// Parametros:
// - tasks[]: vetor com as tarefas.
// - taskCount: quantidade de tarefas no vetor.
void saveTasks(Task tasks[], int taskCount) {
    FILE *file; // Ponteiro para o arquivo que sera aberto.
    int i;      // Contador usado para percorrer o vetor de tarefas.

    // Chama fopen passando:
    // - TASKS_FILE: nome do arquivo, aqui "tarefas.txt".
    // - "w": modo escrita; cria o arquivo ou apaga o conteudo antigo antes de escrever.
    file = fopen(TASKS_FILE, "w");

    // Se fopen retornou NULL, o arquivo nao foi aberto.
    if (file == NULL) {
        printf("Erro ao abrir o arquivo para salvar as tarefas.\n"); // Mostra erro.
        return; // Sai da funcao sem tentar salvar.
    }

    // Percorre todas as tarefas para salvar uma por linha.
    for (i = 0; i < taskCount; i++) {
        // Chama fprintf para escrever no arquivo.
        // Parametros:
        // - file: arquivo onde escrever.
        // - "%d|%s|%s|%d|%d\n": formato da linha salva.
        // - campos da tarefa atual, na mesma ordem do formato.
        fprintf(
            file,
            "%d|%s|%s|%d|%d\n",
            tasks[i].id,
            tasks[i].title,
            tasks[i].category,
            tasks[i].priority,
            tasks[i].status
        );
    }

    fclose(file); // Fecha o arquivo e garante que os dados sejam gravados.
    printf("Tarefas salvas em %s com sucesso!\n", TASKS_FILE); // Confirma o salvamento.
}

// Carrega as tarefas do arquivo texto tarefas.txt para o vetor dinamico.
// Parametros:
// - tasks[]: vetor atual de tarefas.
// - taskCount: ponteiro para a quantidade de tarefas, porque a funcao altera esse valor.
Task *loadTasks(Task tasks[], int *taskCount) {
    FILE *file;       // Ponteiro para o arquivo que sera aberto.
    char line[256];   // Buffer que guarda uma linha lida do arquivo.
    Task loadedTask;  // Variavel temporaria para montar cada tarefa lida.
    Task *temporary;  // Ponteiro temporario usado com realloc.

    // Abre o arquivo de tarefas em modo leitura.
    // Parametros: nome do arquivo e modo "r".
    file = fopen(TASKS_FILE, "r");

    // Se o arquivo ainda nao existe, comeca com a lista vazia.
    if (file == NULL) {
        printf("Arquivo %s ainda nao existe. Comecando com uma lista vazia.\n", TASKS_FILE); // Avisa o usuario.
        return tasks; // Retorna o vetor atual sem alteracao.
    }

    free(tasks);    // Libera qualquer vetor antigo antes de carregar tudo do arquivo.
    tasks = NULL;   // Garante que tasks comece como ponteiro vazio.
    *taskCount = 0; // Zera a quantidade de tarefas antes de carregar.

    // Le uma linha por vez do arquivo.
    // Parametros de fgets:
    // - line: onde a linha sera guardada.
    // - sizeof(line): tamanho maximo do buffer line.
    // - file: arquivo de onde a linha sera lida.
    while (fgets(line, sizeof(line), file) != NULL) {
        // Tenta quebrar a linha no formato id|titulo|categoria|prioridade|status.
        // sscanf recebe a linha, o formato esperado e os enderecos/campos onde salvar os valores.
        if (sscanf(
                line,
                "%d|%99[^|]|%49[^|]|%d|%d",
                &loadedTask.id,
                loadedTask.title,
                loadedTask.category,
                &loadedTask.priority,
                &loadedTask.status
            ) == 5) {
            // Se sscanf retornou 5, todos os 5 campos foram lidos corretamente.
            // Aumenta o vetor para caber mais uma tarefa carregada.
            temporary = realloc(tasks, (*taskCount + 1) * sizeof(Task));

            // Se realloc falhou, fecha o arquivo e retorna o que ja foi carregado.
            if (temporary == NULL) {
                printf("Erro de memoria ao carregar as tarefas.\n"); // Mostra erro.
                fclose(file); // Fecha o arquivo antes de sair.
                return tasks; // Retorna o vetor atual, mesmo que incompleto.
            }

            tasks = temporary;              // Atualiza o ponteiro do vetor.
            tasks[*taskCount] = loadedTask; // Guarda a tarefa carregada na proxima posicao.
            (*taskCount)++;                 // Aumenta a quantidade de tarefas carregadas.
        }
    }

    fclose(file); // Fecha o arquivo depois de terminar a leitura.
    printf("Tarefas carregadas de %s com sucesso!\n", TASKS_FILE); // Confirma o carregamento.

    return tasks; // Retorna o vetor carregado.
}

// Funcao principal: controla o menu e chama as outras funcoes.
int main() {
    Task *tasks = NULL;              // Ponteiro para o vetor dinamico de tarefas; comeca vazio.
    int taskCount = 0, option = 0;   // taskCount conta tarefas; option guarda a opcao do menu.

    // Chama loadTasks passando:
    // - tasks: vetor atual, que no inicio e NULL.
    // - &taskCount: endereco da quantidade, para a funcao poder atualizar esse numero.
    tasks = loadTasks(tasks, &taskCount);

    // Executa o menu pelo menos uma vez e repete enquanto option for diferente de 0.
    do {
        printMenu(); // Chama printMenu sem parametro para mostrar o menu.

        // Le a opcao digitada pelo usuario.
        // Parametros: "%d" para inteiro e &option para salvar na variavel option.
        scanf("%d", &option);

        // Limpa o restante da linha depois do scanf.
        clearInputBuffer();

        // Escolhe o que fazer de acordo com o valor digitado em option.
        switch (option) {
            case 1: // Se option for 1, adiciona uma tarefa.
                // Chama addTask passando o vetor tasks e &taskCount.
                // O retorno pode ser um novo endereco de memoria, entao salvamos de volta em tasks.
                tasks = addTask(tasks, &taskCount);
                break; // Sai do switch.

            case 2: // Se option for 2, lista as tarefas.
                // Chama listTasks passando o vetor tasks e a quantidade taskCount.
                listTasks(tasks, taskCount);
                break; // Sai do switch.

            case 3: // Se option for 3, marca uma tarefa como concluida.
                // Chama completeTask passando o vetor tasks e a quantidade taskCount.
                completeTask(tasks, taskCount);
                break; // Sai do switch.

            case 4: // Se option for 4, remove uma tarefa.
                // Chama removeTask passando o vetor tasks e &taskCount.
                // O retorno pode ser NULL ou um novo endereco, entao salvamos em tasks.
                tasks = removeTask(tasks, &taskCount);
                break; // Sai do switch.

            case 0: // Se option for 0, salva e encerra.
                // Chama saveTasks passando o vetor tasks e a quantidade taskCount.
                saveTasks(tasks, taskCount);
                printf("Saindo do TODO CLI. Ate logo!\n"); // Mostra mensagem de saida.
                break; // Sai do switch.

            default: // Qualquer outro numero cai aqui.
                printf("Opcao invalida. Tente novamente.\n"); // Avisa que a opcao nao existe.
        }
    } while (option != 0); // Repete o menu enquanto o usuario nao escolher 0.

    free(tasks); // Libera a memoria dinamica antes do programa terminar.

    return 0; // Retorna 0 para indicar que o programa terminou com sucesso.
}
