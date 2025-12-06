#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TITLE 128

typedef struct Node {
    char title[MAX_TITLE];
    struct Node *prev;
    struct Node *next;
} Node;

Node* create_node(const char *title) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (!n) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }
    strncpy(n->title, title, MAX_TITLE-1);
    n->title[MAX_TITLE-1] = '\0';
    n->prev = n->next = NULL;
    return n;
}

Node* append(Node *tail, const char *title) {
    Node *n = create_node(title);
    if (tail) {
        tail->next = n;
        n->prev = tail;
    }
    return n;
}

void list_all(Node *head, Node *current) {
    printf("Albums:\n");
    int idx = 1;
    for (Node *p = head; p; p = p->next, idx++) {
        printf(" %2d. %s%s\n", idx, p->title, (p==current)?"  <-- current":"");
    }
}

Node* delete_current(Node **head_ref, Node *current) {
    if (!current) return NULL;
    Node *next = current->next;
    Node *prev = current->prev;

    if (prev) prev->next = next;
    if (next) next->prev = prev;
    if (*head_ref == current) *head_ref = next ? next : prev;

    free(current);

    if (next) return next;
    return prev;
}

void free_all(Node *head) {
    Node *p = head;
    while (p) {
        Node *tmp = p->next;
        free(p);
        p = tmp;
    }
}

int main(void) {
    Node *head = NULL, *tail = NULL, *current = NULL;

    /* Create a small demo collection */
    head = create_node("Album 1 - Sunrise");
    tail = head;
    tail = append(tail, "Album 2 - Ocean");
    tail = append(tail, "Album 3 - Mountains");
    tail = append(tail, "Album 4 - Night");

    /* find true head */
    while (head->prev) head = head->prev;
    current = head; /* start at first */

    printf("Doubly-linked Album Viewer\n");
    printf("Start with a small demo list. Type 'h' for help.\n\n");

    int running = 1;
    while (running) {
        printf("[current] %s\n", current? current->title : "(none)");
        printf("Command (n:next, p:prev, s:show, a:add, d:delete, l:list, h:help, q:quit): ");
        char cmd_buf[256];
        if (!fgets(cmd_buf, sizeof(cmd_buf), stdin)) break;
        char cmd = cmd_buf[0];

        switch (cmd) {
            case 'n':
            case 'N':
                if (!current) {
                    printf("List is empty.\n");
                } else if (current->next == NULL) {
                    printf("Already at the last album. Can't move next.\n");
                } else {
                    current = current->next;
                }
                break;
            case 'p':
            case 'P':
                if (!current) {
                    printf("List is empty.\n");
                } else if (current->prev == NULL) {
                    printf("Already at the first album. Can't move previous.\n");
                } else {
                    current = current->prev;
                }
                break;
            case 's':
            case 'S':
                if (current) printf("Current album: %s\n", current->title);
                else printf("No current album.\n");
                break;
            case 'a':
            case 'A': {
                printf("Enter new album title: ");
                char title[MAX_TITLE];
                if (!fgets(title, sizeof(title), stdin)) break;
                /* remove newline */
                title[strcspn(title, "\r\n")] = '\0';

                Node *newn = create_node(title);
                if (!current) {
                    head = newn;
                    current = newn;
                } else {
                    Node *next = current->next;
                    current->next = newn;
                    newn->prev = current;
                    newn->next = next;
                    if (next) next->prev = newn;
                }
                printf("Added '%s' after current.\n", newn->title);
                break;
            }
            case 'd':
            case 'D': {
                if (!current) {
                    printf("Nothing to delete.\n");
                } else {
                    Node *next_current = delete_current(&head, current);
                    current = next_current;
                    if (!current) printf("List is now empty.\n");
                    else printf("Deleted. New current: %s\n", current->title);
                }
                break;
            }
            case 'l':
            case 'L':
                list_all(head, current);
                break;
            case 'h':
            case 'H':
                printf("Commands:\n");
                printf("  n - next (blocked at last)\n");
                printf("  p - previous (blocked at first)\n");
                printf("  s - show current\n");
                printf("  a - add album after current\n");
                printf("  d - delete current album\n");
                printf("  l - list all albums\n");
                printf("  q - quit\n");
                break;
            case 'q':
            case 'Q':
                running = 0;
                break;
            default:
                printf("Unknown command '%c'. Type 'h' for help.\n", cmd);
        }
        printf("\n");
    }

    free_all(head);
    printf("Goodbye.\n");
    return 0;
}
