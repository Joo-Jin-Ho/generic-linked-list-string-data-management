#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_LEN 50

typedef struct _node {
    struct _node* next;
} node;

typedef int (*FCMP)(const void*, const void*);

void init_list(node** p);
void* llv_insert(void* key, node* base, size_t* num, size_t width);
void* llv_search(void* key, node* base, size_t* num, size_t width, FCMP fcmp);
void* llv_delete(void* key, node* base, size_t* num, size_t width, FCMP fcmp);

int name_cmp(const void* a, const void* b);
void print_list(node* base);
void print_starting_with(node* base, char ch);
void free_list(node* base);

int main(void)
{
    FILE* fp;
    node* head;
    size_t num = 0;
    char temp[MAX_LEN];
    char key = 'k';

    init_list(&head);

    fp = fopen("name.txt", "r");

    if (fp == NULL) {
        printf("File open failed!\n");
        return 1;
    }

    while (fscanf(fp, "%s", temp) != EOF) {
        llv_insert(temp, head, &num, MAX_LEN);
    }

    fclose(fp);

    printf("=== Original List ===\n");
    print_list(head);

    printf("\n=== Words starting with '%c' ===\n", key);
    print_starting_with(head, key);

    printf("\n=== Search test ===\n");
    strcpy(temp, "kathy");

    if (llv_search(temp, head, &num, MAX_LEN, name_cmp) != NULL)
        printf("%s found!\n", temp);
    else
        printf("%s not found!\n", temp);

    printf("\n=== Delete test: delete kathy ===\n");
    strcpy(temp, "kathy");
    llv_delete(temp, head, &num, MAX_LEN, name_cmp);

    print_list(head);

    printf("\n=== Words starting with '%c' after delete ===\n", key);
    print_starting_with(head, key);

    free_list(head);

    return 0;
}

void init_list(node** p)
{
    *p = (node*)malloc(sizeof(node));

    if (*p == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    (*p)->next = NULL;
}

void* llv_insert(void* key, node* base, size_t* num, size_t width)
{
    node* t;
    node* cur;

    t = (node*)malloc(sizeof(node) + width);

    if (t == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    memcpy(t + 1, key, width);
    t->next = NULL;

    cur = base;

    while (cur->next != NULL) {
        cur = cur->next;
    }

    cur->next = t;

    (*num)++;

    return t + 1;
}

void* llv_search(void* key, node* base, size_t* num, size_t width, FCMP fcmp)
{
    node* t;

    t = base->next;

    while (t != NULL && fcmp(t + 1, key) != 0) {
        t = t->next;
    }

    return (t == NULL ? NULL : t + 1);
}

void* llv_delete(void* key, node* base, size_t* num, size_t width, FCMP fcmp)
{
    node* prev;
    node* t;

    prev = base;
    t = base->next;

    while (t != NULL && fcmp(t + 1, key) != 0) {
        prev = t;
        t = t->next;
    }

    if (t == NULL) {
        printf("Delete failed: not found\n");
        return NULL;
    }

    prev->next = t->next;
    free(t);
    (*num)--;

    printf("Delete success\n");

    return base;
}

int name_cmp(const void* a, const void* b)
{
    return strcmp((const char*)a, (const char*)b);
}

void print_list(node* base)
{
    node* t;

    t = base->next;

    while (t != NULL) {
        printf("%s\n", (char*)(t + 1));
        t = t->next;
    }
}

void print_starting_with(node* base, char ch)
{
    node* t;
    int found = 0;

    t = base->next;

    while (t != NULL) {
        char* name = (char*)(t + 1);

        if (name[0] == ch) {
            printf("%s\n", name);
            found = 1;
        }

        t = t->next;
    }

    if (!found) {
        printf("No word starts with '%c'.\n", ch);
    }
}

void free_list(node* base)
{
    node* t;
    node* next;

    t = base;

    while (t != NULL) {
        next = t->next;
        free(t);
        t = next;
    }
}