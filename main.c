#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

// ============================================================================
// DATA STRUCTURE DEFINITION: Singly Linked List Node
// ============================================================================
typedef struct Task {
    int id;
    char title[100];
    int priority;          // 1 = High, 2 = Medium, 3 = Low
    char deadline[15];     // Format: YYYY-MM-DD (allows direct lexicographical sorting)
    int isCompleted;       // 0 = Pending, 1 = Completed
    struct Task* next;
} Task;

// Global Head Pointer & Auto-Increment ID Counter
Task* head = NULL;
int nextTaskId = 101;

// ============================================================================
// UTILITY FUNCTIONS
// ============================================================================
void clearInputBuffer() {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void readLine(char* buffer, int size) {
    if (fgets(buffer, size, stdin) != NULL) {
        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[len - 1] = '\0';
        }
    }
}

const char* getPriorityLabel(int priority) {
    switch (priority) {
        case 1: return "HIGH";
        case 2: return "MEDIUM";
        case 3: return "LOW";
        default: return "UNKNOWN";
    }
}

// Helper for case-insensitive keyword search
int containsIgnoreCase(const char* text, const char* keyword) {
    char textLower[100], keyLower[100];
    int i;
    for (i = 0; text[i] && i < 99; i++) textLower[i] = tolower((unsigned char)text[i]);
    textLower[i] = '\0';

    for (i = 0; keyword[i] && i < 99; i++) keyLower[i] = tolower((unsigned char)keyword[i]);
    keyLower[i] = '\0';

    return strstr(textLower, keyLower) != NULL;
}

void printTableHeader() {
    printf("\n=================================================================================\n");
    printf("%-6s %-32s %-10s %-14s %-12s\n", "ID", "Title", "Priority", "Deadline", "Status");
    printf("=================================================================================\n");
}

void printTaskRow(const Task* t) {
    printf("%-6d %-32s %-10s %-14s %-12s\n",
           t->id,
           t->title,
           getPriorityLabel(t->priority),
           t->deadline,
           t->isCompleted ? "COMPLETED" : "PENDING");
}

// ============================================================================
// MODULE 1: Task Creation Module (Linked List Node Insertion)
// ============================================================================
Task* createTaskNode(const char* title, int priority, const char* deadline) {
    Task* newNode = (Task*)malloc(sizeof(Task));
    if (!newNode) {
        printf("[!] Memory allocation failed!\n");
        return NULL;
    }
    newNode->id = nextTaskId++;
    strncpy(newNode->title, title, sizeof(newNode->title) - 1);
    newNode->title[sizeof(newNode->title) - 1] = '\0';
    newNode->priority = (priority >= 1 && priority <= 3) ? priority : 2;
    strncpy(newNode->deadline, deadline, sizeof(newNode->deadline) - 1);
    newNode->deadline[sizeof(newNode->deadline) - 1] = '\0';
    newNode->isCompleted = 0;
    newNode->next = NULL;
    return newNode;
}

void addTask() {
    char title[100];
    char deadline[15];
    int priority;

    printf("\n--- Add New Task ---\n");
    clearInputBuffer();
    printf("Enter Task Title: ");
    readLine(title, sizeof(title));

    printf("Enter Priority (1 = High, 2 = Medium, 3 = Low): ");
    if (scanf("%d", &priority) != 1 || priority < 1 || priority > 3) {
        printf("[!] Invalid priority entered. Defaulting to Medium (2).\n");
        priority = 2;
        clearInputBuffer();
    } else {
        clearInputBuffer();
    }

    printf("Enter Deadline (YYYY-MM-DD): ");
    readLine(deadline, sizeof(deadline));

    Task* newTask = createTaskNode(title, priority, deadline);
    if (!newTask) return;

    // Insert at the end of the linked list to preserve creation order
    if (head == NULL) {
        head = newTask;
    } else {
        Task* temp = head;
        while (temp->next != NULL) {
            temp = temp->next;
        }
        temp->next = newTask;
    }

    printf("[+] Task added successfully! Assigned Task ID: %d\n", newTask->id);
}

// ============================================================================
// MODULE 2: Task Update and Deletion Module
// ============================================================================
Task* findTaskById(int id) {
    Task* temp = head;
    while (temp != NULL) {
        if (temp->id == id) return temp;
        temp = temp->next;
    }
    return NULL;
}

void editTask() {
    int id;
    printf("\nEnter Task ID to edit: ");
    if (scanf("%d", &id) != 1) {
        clearInputBuffer();
        printf("[!] Invalid ID.\n");
        return;
    }

    Task* target = findTaskById(id);
    if (!target) {
        printf("[!] Task ID %d not found.\n", id);
        return;
    }

    clearInputBuffer();
    printf("Editing Task [%d]: %s\n", target->id, target->title);

    printf("Enter New Title: ");
    readLine(target->title, sizeof(target->title));

    printf("Enter New Priority (1 = High, 2 = Medium, 3 = Low): ");
    int p;
    if (scanf("%d", &p) == 1 && p >= 1 && p <= 3) {
        target->priority = p;
    }
    clearInputBuffer();

    printf("Enter New Deadline (YYYY-MM-DD): ");
    readLine(target->deadline, sizeof(target->deadline));

    printf("[+] Task updated successfully!\n");
}

void markTaskCompleted() {
    int id;
    printf("\nEnter Task ID to mark as completed: ");
    if (scanf("%d", &id) != 1) {
        clearInputBuffer();
        printf("[!] Invalid ID.\n");
        return;
    }

    Task* target = findTaskById(id);
    if (!target) {
        printf("[!] Task ID %d not found.\n", id);
        return;
    }

    target->isCompleted = 1;
    printf("[+] Task '%s' marked as COMPLETED.\n", target->title);
}

void deleteTask() {
    int id;
    printf("\nEnter Task ID to delete: ");
    if (scanf("%d", &id) != 1) {
        clearInputBuffer();
        printf("[!] Invalid ID.\n");
        return;
    }

    if (head == NULL) {
        printf("[!] Task list is empty.\n");
        return;
    }

    Task* temp = head;
    Task* prev = NULL;

    // Case 1: Head node holds the target ID
    if (temp != NULL && temp->id == id) {
        head = temp->next;
        printf("[+] Deleted Task: %s\n", temp->title);
        free(temp);
        return;
    }

    // Case 2: Search for the node to unlink
    while (temp != NULL && temp->id != id) {
        prev = temp;
        temp = temp->next;
    }

    if (temp == NULL) {
        printf("[!] Task ID %d not found.\n", id);
        return;
    }

    prev->next = temp->next;
    printf("[+] Deleted Task: %s\n", temp->title);
    free(temp);
}

// ============================================================================
// MODULE 3: Task Sorting Module (Merge Sort on Singly Linked List)
// ============================================================================
// Criteria: 1 = Priority, 2 = Deadline, 3 = Title
int compareTasks(const Task* a, const Task* b, int criteria) {
    if (criteria == 1) {
        // Ascending priority (1 = High comes before 3 = Low)
        if (a->priority != b->priority)
            return a->priority < b->priority;
        return strcmp(a->deadline, b->deadline) <= 0; // Tie-breaker: earlier deadline
    } else if (criteria == 2) {
        // Ascending chronological deadline (YYYY-MM-DD)
        return strcmp(a->deadline, b->deadline) <= 0;
    } else {
        // Alphabetical by title (case-insensitive)
        return strcasecmp(a->title, b->title) <= 0;
    }
}

// Splits the linked list into front and back halves using Slow/Fast pointers
void splitList(Task* source, Task** frontRef, Task** backRef) {
    Task* fast = source->next;
    Task* slow = source;

    while (fast != NULL) {
        fast = fast->next;
        if (fast != NULL) {
            slow = slow->next;
            fast = fast->next;
        }
    }

    *frontRef = source;
    *backRef = slow->next;
    slow->next = NULL;
}

// Recursively merges two sorted linked lists
Task* sortedMerge(Task* a, Task* b, int criteria) {
    if (a == NULL) return b;
    if (b == NULL) return a;

    Task* result = NULL;
    if (compareTasks(a, b, criteria)) {
        result = a;
        result->next = sortedMerge(a->next, b, criteria);
    } else {
        result = b;
        result->next = sortedMerge(a, b->next, criteria);
    }
    return result;
}

void mergeSort(Task** headRef, int criteria) {
    Task* currentHead = *headRef;
    if (currentHead == NULL || currentHead->next == NULL) {
        return;
    }

    Task* a;
    Task* b;
    splitList(currentHead, &a, &b);

    mergeSort(&a, criteria);
    mergeSort(&b, criteria);

    *headRef = sortedMerge(a, b, criteria);
}

void sortTasksMenu() {
    if (head == NULL) {
        printf("\n[!] No tasks available to sort.\n");
        return;
    }

    int criteria;
    printf("\n--- Sort Tasks By ---\n");
    printf("1. Priority (High to Low)\n");
    printf("2. Deadline (Earliest First)\n");
    printf("3. Title (A to Z)\n");
    printf("Enter choice: ");

    if (scanf("%d", &criteria) != 1 || criteria < 1 || criteria > 3) {
        clearInputBuffer();
        printf("[!] Invalid sorting option.\n");
        return;
    }

    mergeSort(&head, criteria);
    printf("[+] Tasks sorted successfully!\n");
}

// ============================================================================
// MODULE 4: Task Display and Filter Module
// ============================================================================
// filterMode: 0 = All, 1 = Pending Only, 2 = Completed Only
void displayTasks(int filterMode) {
    if (head == NULL) {
        printf("\n[!] No tasks found in the list.\n");
        return;
    }

    printTableHeader();
    Task* temp = head;
    int count = 0;

    while (temp != NULL) {
        int show = 0;
        if (filterMode == 0) show = 1;
        else if (filterMode == 1 && temp->isCompleted == 0) show = 1;
        else if (filterMode == 2 && temp->isCompleted == 1) show = 1;

        if (show) {
            printTaskRow(temp);
            count++;
        }
        temp = temp->next;
    }

    if (count == 0) {
        printf("No tasks match the selected filter.\n");
    }
    printf("=================================================================================\n");
}

void searchTasksByKeyword() {
    if (head == NULL) {
        printf("\n[!] Task list is empty.\n");
        return;
    }

    char keyword[100];
    clearInputBuffer();
    printf("\nEnter keyword to search in task titles: ");
    readLine(keyword, sizeof(keyword));

    printTableHeader();
    Task* temp = head;
    int found = 0;

    while (temp != NULL) {
        if (containsIgnoreCase(temp->title, keyword)) {
            printTaskRow(temp);
            found++;
        }
        temp = temp->next;
    }

    if (found == 0) {
        printf("No tasks found matching '%s'.\n", keyword);
    }
    printf("=================================================================================\n");
}

// Frees all dynamically allocated nodes on exit
void freeAllTasks() {
    Task* current = head;
    while (current != NULL) {
        Task* nextNode = current->next;
        free(current);
        current = nextNode;
    }
    head = NULL;
}

// Seeds initial sample tasks for immediate demonstration
void seedSampleTasks() {
    Task* t1 = createTaskNode("Submit DSA Project Report", 1, "2026-11-25");
    Task* t2 = createTaskNode("Buy Groceries and Milk", 3, "2026-11-21");
    Task* t3 = createTaskNode("Prepare OS Exam Notes", 2, "2026-11-23");
    t1->next = t2;
    t2->next = t3;
    head = t1;
}

// ============================================================================
// MAIN MENU DRIVER
// ============================================================================
int main() {
    int choice;
    seedSampleTasks();

    while (1) {
        printf("\n=============================================\n");
        printf("       DSA TO-DO LIST & TASK MANAGER (C)     \n");
        printf("=============================================\n");
        printf(" [Module 1: Task Creation]\n");
        printf("  1. Add New Task\n");
        printf(" [Module 2: Update & Deletion]\n");
        printf("  2. Edit Existing Task\n");
        printf("  3. Mark Task as Completed\n");
        printf("  4. Delete Task\n");
        printf(" [Module 3: Sorting]\n");
        printf("  5. Sort Tasks (Priority / Deadline / Title)\n");
        printf(" [Module 4: Display & Filter]\n");
        printf("  6. Display All Tasks\n");
        printf("  7. Display Pending Tasks\n");
        printf("  8. Display Completed Tasks\n");
        printf("  9. Search Task by Keyword\n");
        printf("  0. Exit\n");
        printf("---------------------------------------------\n");
        printf("Enter your choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("[!] Invalid input. Please enter a number.\n");
            clearInputBuffer();
            continue;
        }

        switch (choice) {
            case 1: addTask(); break;
            case 2: editTask(); break;
            case 3: markTaskCompleted(); break;
            case 4: deleteTask(); break;
            case 5: sortTasksMenu(); displayTasks(0); break;
            case 6: displayTasks(0); break;
            case 7: displayTasks(1); break;
            case 8: displayTasks(2); break;
            case 9: searchTasksByKeyword(); break;
            case 0:
                freeAllTasks();
                printf("Memory freed. Exiting Task Manager. Goodbye!\n");
                return 0;
            default:
                printf("[!] Invalid option. Please try again.\n");
        }
    }
}