#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_STR_LEN 1000

// Structure representing a node in the history stack
struct HistoryNode {
    char text[MAX_STR_LEN];
    struct HistoryNode* next;
};

// Function to create a new history node
struct HistoryNode* createHistoryNode(const char* text) {
    struct HistoryNode* newNode = (struct HistoryNode*)malloc(sizeof(struct HistoryNode));
    if (newNode) {
        strcpy(newNode->text, text);
        newNode->next = NULL;
    }
    return newNode;
}

// Function to push a new history node onto the stack
void pushHistoryNode(struct HistoryNode** top, const char* text) {
    struct HistoryNode* newNode = createHistoryNode(text);
    newNode->next = *top;
    *top = newNode;
}

// Function to pop the top history node from the stack
void popHistoryNode(struct HistoryNode** top) {
    if (*top == NULL) {
        printf("History stack is empty\n");
        return;
    }

    struct HistoryNode* temp = *top;
    *top = (*top)->next;
    free(temp);
}

// Function to clear the history stack
void clearHistory(struct HistoryNode** top) {
    while (*top != NULL) {
        popHistoryNode(top);
    }
}

// Function to print the contents of the history stack
void printHistory(struct HistoryNode* top) {
    printf("Undo/Redo History:\n");
    while (top != NULL) {
        printf("%s\n", top->text);
        top = top->next;
    }
}

int main() {
    char text[MAX_STR_LEN];
    struct HistoryNode* undoHistory = NULL;
    struct HistoryNode* redoHistory = NULL;

    printf("Simple Text Editor with Undo/Redo Functionality\n");
    printf("Enter text (type 'undo' to undo, 'redo' to redo, 'exit' to quit):\n");

    while (1) {
        printf("> ");
        fgets(text, MAX_STR_LEN, stdin);

        // Remove trailing newline character
        text[strcspn(text, "\n")] = '\0';

        if (strcmp(text, "exit") == 0) {
            break;
        } else if (strcmp(text, "undo") == 0) {
            if (undoHistory != NULL) {
                pushHistoryNode(&redoHistory, undoHistory->text);
                popHistoryNode(&undoHistory);
                printf("Undo successful\n");
            } else {
                printf("Nothing to undo\n");
            }
        } else if (strcmp(text, "redo") == 0) {
            if (redoHistory != NULL) {
                pushHistoryNode(&undoHistory, redoHistory->text);
                popHistoryNode(&redoHistory);
                printf("Redo successful\n");
            } else {
                printf("Nothing to redo\n");
            }
        } else {
            // Add text to undo history
            pushHistoryNode(&undoHistory, text);
            // Clear redo history
            clearHistory(&redoHistory);
            printf("Text added: %s\n", text);
        }

        printf("\n");
        printHistory(undoHistory);
        printf("\n");
    }

    // Free memory used by history stack
    clearHistory(&undoHistory);
    clearHistory(&redoHistory);

    return 0;
}
