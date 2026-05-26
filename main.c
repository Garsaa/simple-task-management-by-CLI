#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define TITLE_SIZE 100
#define CATEGORY_SIZE 50
#define TASKS_FILE "tarefas.txt"

// Struct de uma tarefa
typedef struct {
    int id;
    char title[TITLE_SIZE];
    char category[CATEGORY_SIZE];
    int priority; // 1 = baixa, 2 = media, 3 = alta
    int status;   // 0 = pendente, 1 = concluida
} Task;

// Limpa o buffer do teclado depois de ler numeros com scanf.
void clearInputBuffer() {
    int character;

    // Este loop é só pra descartar os caracteres restantes.
    while ((character = getchar()) != '\n' && character != EOF) {
    }
}

// Retorna a prioridade como texto na hora de listar as tarefas.
char *priorityText(int priority) {
    if (priority == 1) {
        return "baixa";
    }

    if (priority == 2) {
        return "media";
    }

    return "alta";
}

// Imprime o menu principal do TODO CLI.
void printMenu() {
    printf("\n");
    printf("=====================================\n");
    printf("              TODO CLI               \n");
    printf("=====================================\n");
    printf("1. Adicionar tarefa\n");
    printf("2. Listar tarefas\n");
    printf("3. Marcar tarefa como concluida\n");
    printf("4. Remover tarefa\n");
    printf("0. Sair\n");
    printf("-------------------------------------\n");
    printf("Escolha uma opcao: ");
}

// Calcula o proximo id usando o maior id ja existente na lista.
int getNextId(Task tasks[], int taskCount) {
    int highestId = 0;
    int i;

    for (i = 0; i < taskCount; i++) {
        if (tasks[i].id > highestId) {
            highestId = tasks[i].id;
        }
    }

    return highestId + 1;
}

// Adiciona uma nova tarefa usando realloc para aumentar o vetor dinamico.
Task *addTask(Task tasks[], int *taskCount) {
    Task newTask;
    Task *temporary;

    newTask.id = getNextId(tasks, *taskCount);

    printf("Titulo: ");
    fgets(newTask.title, TITLE_SIZE, stdin);
    newTask.title[strcspn(newTask.title, "\n")] = '\0';

    printf("Categoria: ");
    fgets(newTask.category, CATEGORY_SIZE, stdin);
    newTask.category[strcspn(newTask.category, "\n")] = '\0';

    printf("Prioridade (1 = baixa, 2 = media, 3 = alta): ");
    scanf("%d", &newTask.priority);
    clearInputBuffer();

    if (newTask.priority < 1 || newTask.priority > 3) {
        printf("Prioridade invalida. A tarefa sera cadastrada como baixa.\n");
        newTask.priority = 1;
    }

    newTask.status = 0;

    temporary = realloc(tasks, (*taskCount + 1) * sizeof(Task));

    if (temporary == NULL) {
        printf("Erro: nao foi possivel alocar memoria para a nova tarefa.\n");
        return tasks;
    }

    tasks = temporary;
    tasks[*taskCount] = newTask;
    (*taskCount)++;

    printf("Tarefa adicionada com sucesso!\n");

    return tasks;
}

// Lista todas as tarefas cadastradas no vetor dinamico.
void listTasks(Task tasks[], int taskCount) {
    int i;

    if (taskCount == 0) {
        printf("\nNenhuma tarefa cadastrada.\n");
        return;
    }

    printf("\n============= TAREFAS =============\n");

    for (i = 0; i < taskCount; i++) {
        printf("ID: %d\n", tasks[i].id);
        printf("Titulo: %s\n", tasks[i].title);
        printf("Categoria: %s\n", tasks[i].category);
        printf("Prioridade: %s\n", priorityText(tasks[i].priority));
        printf("Status: %s\n", tasks[i].status == 1 ? "concluida" : "pendente");
        printf("---------------------------------\n");
    }
}

// Marca uma tarefa como concluida procurando pelo id informado.
void completeTask(Task tasks[], int taskCount) {
    int id;
    int i;

    printf("Digite o ID da tarefa que deseja concluir: ");
    scanf("%d", &id);
    clearInputBuffer();

    for (i = 0; i < taskCount; i++) {
        if (tasks[i].id == id) {
            tasks[i].status = 1;
            printf("Tarefa marcada como concluida!\n");
            return;
        }
    }

    printf("Tarefa com ID %d nao encontrada.\n", id);
}

// Remove uma tarefa do vetor e usa realloc para diminuir a memoria usada.
Task *removeTask(Task tasks[], int *taskCount) {
    int id;
    int position = -1;
    int i;
    Task *temporary;

    printf("Digite o ID da tarefa que deseja remover: ");
    scanf("%d", &id);
    clearInputBuffer();

    for (i = 0; i < *taskCount; i++) {
        if (tasks[i].id == id) {
            position = i;
            break;
        }
    }

    if (position == -1) {
        printf("Tarefa com ID %d nao encontrada.\n", id);
        return tasks;
    }

    for (i = position; i < *taskCount - 1; i++) {
        tasks[i] = tasks[i + 1];
    }

    (*taskCount)--;

    if (*taskCount == 0) {
        free(tasks);
        printf("Tarefa removida com sucesso!\n");
        return NULL;
    }

    temporary = realloc(tasks, (*taskCount) * sizeof(Task));

    if (temporary != NULL) {
        tasks = temporary;
    }

    printf("Tarefa removida com sucesso!\n");

    return tasks;
}

// Salva todas as tarefas no arquivo texto tarefas.txt.
void saveTasks(Task tasks[], int taskCount) {
    FILE *file;
    int i;

    file = fopen(TASKS_FILE, "w");

    if (file == NULL) {
        printf("Erro ao abrir o arquivo para salvar as tarefas.\n");
        return;
    }

    for (i = 0; i < taskCount; i++) {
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

    fclose(file);
    printf("Tarefas salvas em %s com sucesso!\n", TASKS_FILE);
}

// Carrega as tarefas do arquivo texto tarefas.txt para o vetor dinamico.
Task *loadTasks(Task tasks[], int *taskCount) {
    FILE *file;
    char line[256];
    Task loadedTask;
    Task *temporary;

    file = fopen(TASKS_FILE, "r");

    if (file == NULL) {
        printf("Arquivo %s ainda nao existe. Comecando com uma lista vazia.\n", TASKS_FILE);
        return tasks;
    }

    free(tasks);
    tasks = NULL;
    *taskCount = 0;

    while (fgets(line, sizeof(line), file) != NULL) {
        if (sscanf(
                line,
                "%d|%99[^|]|%49[^|]|%d|%d",
                &loadedTask.id,
                loadedTask.title,
                loadedTask.category,
                &loadedTask.priority,
                &loadedTask.status
            ) == 5) {
            temporary = realloc(tasks, (*taskCount + 1) * sizeof(Task));

            if (temporary == NULL) {
                printf("Erro de memoria ao carregar as tarefas.\n");
                fclose(file);
                return tasks;
            }

            tasks = temporary;
            tasks[*taskCount] = loadedTask;
            (*taskCount)++;
        }
    }

    fclose(file);
    printf("Tarefas carregadas de %s com sucesso!\n", TASKS_FILE);

    return tasks;
}

// Funcao principal: controla o menu e chama as outras funcoes.
int main() {
    Task *tasks = NULL;
    int taskCount = 0, option = 0;

    tasks = loadTasks(tasks, &taskCount);

    do {
        printMenu();
        scanf("%d", &option);
        clearInputBuffer();

        switch (option) {
            case 1:
                tasks = addTask(tasks, &taskCount);
                break;
            case 2:
                listTasks(tasks, taskCount);
                break;
            case 3:
                completeTask(tasks, taskCount);
                break;
            case 4:
                tasks = removeTask(tasks, &taskCount);
                break;
            case 0:
                saveTasks(tasks, taskCount);
                printf("Saindo do TODO CLI. Ate logo!\n");
                break;
            default:
                printf("Opcao invalida. Tente novamente.\n");
        }
    } while (option != 0);

    free(tasks);

    return 0;
}
