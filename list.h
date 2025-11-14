#ifndef LIST_H
#define LIST_H

#include "include.h"

typedef struct Node {
            int    value;
            size_t next ;
            size_t prev ;
            } Node;

typedef struct List {
            int    free;
            Node*  contents  ;
            size_t size      ;
            size_t capacity  ;
            } List;

List* list_create();
void list_destroy(List* cnucok);
void list_insert_after(List* cnucok, size_t ind, int value);
int list_erase(List* cnucok, size_t ind);
void list_push_front(List* cnucok, int value);
void list_push_back(List* cnucok, int value);
int list_pop_front(List* cnucok);
int list_pop_back(List* cnucok);
void get_free(List* cnucok);
void list_dump_graphviz(List* list, const char* filename, int* file_number);

#endif // LIST_H
