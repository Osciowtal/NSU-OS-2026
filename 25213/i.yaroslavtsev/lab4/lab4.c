#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char *str;
    struct Node *next;
} Node;

Node* create_node(char *buffer) {
    Node *new_node = malloc(sizeof(Node));
    if (new_node == NULL) {
        perror("malloc");
        return NULL;
    }

    size_t len = strlen(buffer) + 1; // '\0'
    new_node->str = malloc(len);
    if (new_node->str == NULL) {
        perror("malloc");
        free(new_node);
        return NULL;
    }

    memcpy(new_node->str, buffer, len);
    new_node->next = NULL;
    return new_node;
}

void free_all(Node *head) {
    Node *cur = head;
    while (cur != NULL) {
        Node *next = cur->next;
        free(cur->str);
        free(cur);
        cur = next;
    }
}

int main(void) {
    char buffer[BUFSIZ];
    Node *head = NULL;
    Node *tail = NULL;

    while (fgets(buffer, sizeof(buffer), stdin) != NULL) {
        if (buffer[0] == '.') {
            break;
        }
        Node *new_node = create_node(buffer);
        if (new_node == NULL) {
            free_all(head);
            return EXIT_FAILURE;
        }
        if (head == NULL) {
            head = new_node;
        } else {
            tail->next = new_node;
        }
        tail = new_node;
    }

    for (Node *curr = head; curr != NULL; curr = curr->next) {
        fputs(curr->str, stdout);
    }
    free_all(head);
    return EXIT_SUCCESS;
}
