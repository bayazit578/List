#include <stdio.h>

#include "list.h"
#include "image_create.h"

int main() {
    List* cnucok = list_create();
    if (cnucok == NULL) {
        return 1;
    }

    int file_number = 0;

    list_insert_after(cnucok, 0, 65);
    // printf("free: %d, size: %d, capacity: %d\n", cnucok->free, cnucok->size, cnucok->capacity);
    list_dump_graphviz(cnucok, "list.dot", &file_number);

    list_insert_after(cnucok, 1, 97);
    list_dump_graphviz(cnucok, "list.dot", &file_number);

    list_insert_after(cnucok, 2, 21);
    list_dump_graphviz(cnucok, "list.dot", &file_number);

    list_erase(cnucok, 2);
    list_dump_graphviz(cnucok, "list.dot", &file_number);

    list_dump_graphviz(cnucok, "list.dot", &file_number);

    combine_all_svg_files(file_number);

    list_destroy(cnucok);

    return 0;
}
