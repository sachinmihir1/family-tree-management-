#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct Node {
    char name[30];
    struct Node *parent;
    struct Node *firstChild;
    struct Node *nextSibling;
} Node;

Node* createNode(const char *name) {
    Node *n = (Node*)malloc(sizeof(Node));
    if (n == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }
    strcpy(n->name, name);
    n->parent = NULL;
    n->firstChild = NULL;
    n->nextSibling = NULL;
    return n;
}

Node* search(Node *root, const char *name) {
    if (root == NULL) {
        return NULL;
    }
    if (strcmp(root->name, name) == 0) {
        return root;
    }
    Node *res = search(root->firstChild, name);
    if (res != NULL) {
        return res;
    }
    return search(root->nextSibling, name);
}

void addChild(Node *root, const char *pName, const char *cName) {
    Node *p = search(root, pName);
    if (p == NULL) {
        printf("Parent '%s' not found!\n", pName);
        return;
    }
    Node *c = createNode(cName);
    c->parent = p;
    if (p->firstChild == NULL) {
        p->firstChild = c;
    } else {
        Node *t = p->firstChild;
        while (t->nextSibling != NULL) {
            t = t->nextSibling;
        }
        t->nextSibling = c;
    }
    printf("Added '%s' under '%s'.\n", cName, pName);
}

void freeTree(Node *root) {
    if (root == NULL) {
        return;
    }
    freeTree(root->firstChild);
    freeTree(root->nextSibling);
    free(root);
}

void deleteMember(Node **root, const char *name) {
    if (*root == NULL) {
        printf("Tree is empty!\n");
        return;
    }
    if (strcmp((*root)->name, name) == 0) {
        freeTree(*root);
        *root = NULL;
        printf("Root '%s' and entire tree deleted.\n", name);
        return;
    }
    Node *t = search(*root, name);
    if (t == NULL) {
        printf("Member '%s' not found!\n", name);
        return;
    }
    Node *p = t->parent;
    if (p->firstChild == t) {
        p->firstChild = t->nextSibling;
    } else {
        Node *prev = p->firstChild;
        while (prev->nextSibling != t) {
            prev = prev->nextSibling;
        }
        prev->nextSibling = t->nextSibling;
    }
    t->nextSibling = NULL;
    freeTree(t);
    printf("Deleted '%s' and all descendants.\n", name);
}

void display(Node *root, int level) {
    int i;
    if (root == NULL) {
        return;
    }
    for (i = 0; i < level; i++) {
        printf("  ");
    }
    printf("|-- %s\n", root->name);
    display(root->firstChild, level + 1);
    display(root->nextSibling, level);
}

void relations(Node *root, const char *name) {
    Node *t = search(root, name);
    Node *c;
    if (t == NULL) {
        printf("Member '%s' not found!\n", name);
        return;
    }
    printf("Parent: %s\n", t->parent != NULL ? t->parent->name : "None");
    printf("Children: ");
    if (t->firstChild == NULL) {
        printf("None");
    } else {
        for (c = t->firstChild; c != NULL; c = c->nextSibling) {
            printf("%s ", c->name);
        }
    }
    printf("\n");
}

int main(void) {
    Node *root = NULL;
    int ch;
    char n1[30], n2[30];

    while (1) {
        printf("\n1.Root  2.Insert  3.Display(Traverse)  4.Delete  5.Relations  6.Exit\nChoice: ");
        if (scanf("%d", &ch) != 1) {
            break;
        }
        if (ch == 1) {
            printf("Name: ");
            if (scanf("%29s", n1) != 1) break;
            if (root != NULL) freeTree(root);
            root = createNode(n1);
            printf("Root '%s' created.\n", n1);
        } else if (ch == 2) {
            if (root == NULL) {
                printf("Create root first!\n");
                continue;
            }
            printf("Parent & Child Name: ");
            if (scanf("%29s %29s", n1, n2) != 2) break;
            addChild(root, n1, n2);
        } else if (ch == 3) {
            if (root == NULL) {
                printf("Family tree is empty.\n");
            } else {
                display(root, 0);
            }
        } else if (ch == 4) {
            printf("Name to Delete: ");
            if (scanf("%29s", n1) != 1) break;
            deleteMember(&root, n1);
        } else if (ch == 5) {
            printf("Name: ");
            if (scanf("%29s", n1) != 1) break;
            relations(root, n1);
        } else {
            break;
        }
    }
    freeTree(root);
    return 0;
}