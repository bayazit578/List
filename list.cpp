#include "list.h"

#include "include.h"
#include "image_create.h"

const int POISON = 0xDEFACED;

List* list_create() {
    List* cnucok = (List*)calloc(1, sizeof(List));
    if (cnucok == NULL) {
        fprintf(stderr, RED "List allocation error." RESET);
        return NULL;
    }

    cnucok->contents = (Node*)calloc(1, sizeof(Node));
    cnucok->free = -1;
    cnucok->size = 1;
    cnucok->capacity = 1;

    Node* node = cnucok->contents;
    node[0].value = 0;
    node[0].next = 0;
    node[0].prev = 0;

    get_free(cnucok);

    return cnucok;
}

void list_destroy(List* cnucok) {
    free(cnucok->contents);
    cnucok->capacity = 0;
    cnucok->size = 0;
    cnucok->free = 0;
    free(cnucok);
}

void list_insert_after(List* cnucok, size_t ind, int value) {
    //создание промеж переменных для читаемости

    size_t new_next_ind = cnucok->size;
    cnucok->size++;

    if(cnucok->size >= cnucok->capacity) {
        cnucok->capacity *= 2;
        cnucok->contents = (Node*)realloc(cnucok->contents, cnucok->capacity * sizeof(Node));
        for(int i = cnucok->size; i < cnucok->capacity; i++) {
            cnucok->contents[i].value = POISON;
            cnucok->contents[i].next = i + 1;
            cnucok->contents[i].prev = i - 1;
            if(i + 1 >= cnucok->capacity)
                cnucok->contents[i].next = cnucok->size;

            if(i - 1 < cnucok->size)
                cnucok->contents[i].prev = cnucok->capacity - 1;
        }
    }

    // printf("size:%d capacity:%d\n", cnucok->size, cnucok->capacity);

    size_t old_next_ind = cnucok->contents[ind].next;
    // printf("%d %d\n", cnucok->contents[ind].next, cnucok->contents[old_next_ind].prev);

    cnucok->contents[new_next_ind].value = value;
    cnucok->contents[new_next_ind].next = cnucok->contents[ind].next;
    cnucok->contents[new_next_ind].prev = cnucok->contents[old_next_ind].prev;

    cnucok->contents[ind].next = new_next_ind;
    cnucok->contents[old_next_ind].prev = new_next_ind;
    // printf("node%d: value: %d, next: %d, prev: %d\n", new_next_ind, cnucok->contents[new_next_ind].value,
    //                                                   cnucok->contents[new_next_ind].next,
    //                                                   cnucok->contents[new_next_ind].prev);
    get_free(cnucok);
}

int list_erase(List* cnucok, size_t ind) {
    int value = cnucok->contents[ind].value;

    cnucok->contents[ind].value = POISON;
    size_t ind_prev = cnucok->contents[ind].prev;
    size_t ind_next = cnucok->contents[ind].next;

    cnucok->contents[ind_prev].next = ind_next;
    cnucok->contents[ind_next].prev = ind_prev;

    size_t first_empty_ind = cnucok->free;
    size_t last_empty_ind = cnucok->contents[first_empty_ind].prev;
    cnucok->contents[ind].next = cnucok->free;
    cnucok->contents[ind].prev = last_empty_ind;

    cnucok->contents[first_empty_ind].prev = ind;
    cnucok->contents[last_empty_ind].next = ind;

    cnucok->free = ind;

    get_free(cnucok);
    return value;
}

void list_push_front(List* cnucok, int value) {
    list_insert_after(cnucok, 0, value);
}

void list_push_back(List* cnucok, int value) {
    list_insert_after(cnucok, cnucok->contents[0].prev, value);
}

int list_pop_front(List* cnucok) {
    int value = list_erase(cnucok, cnucok->contents[0].next);
    return value;
}

int list_pop_back(List* cnucok) {
    int value = list_erase(cnucok, cnucok->contents[0].prev);
    return value;
}

void get_free(List* cnucok) {
    size_t size = cnucok->size;
    size_t capacity = cnucok->capacity;

    if(size == capacity)
        cnucok->free = -1;
    else
        cnucok->free = size;
}

void list_dump_graphviz(List* cnucok, const char* filename, int* file_number) {
    if (cnucok == NULL) {
        fprintf(stderr, RED "List is NULL" RESET "\n");
        return;
    }
    FILE* dot_file = fopen(filename, "w");
    if (dot_file == NULL) {
        fprintf(stderr, RED "Cannot create DOT file" RESET "\n");
        return;
    }

    fprintf(dot_file, "digraph G {\n");
    fprintf(dot_file, "    rankdir=TB;\n");
    // fprintf(dot_file, "    splines=ortho;\n");
    fprintf(dot_file, "    bgcolor=\"transparent\";\n");
    // fprintf(dot_file, "    nodesep=0.75\n");

    fprintf(dot_file, "    node [shape=plaintext, "
                                "style=filled, "
                                "gradientangle=0, "
                                "color=\"white\", "
                                "fontname=\"Times New Roman\", "
                                "fontcolor=\"white\", "
                                "fontsize=15];\n\n");

    //HEAD, TAIL, FREE
    fprintf(dot_file, "    subgraph cluster_controls {\n");
    fprintf(dot_file, "        rankdir=TB;\n");
    fprintf(dot_file, "        rank=same;\n");
    fprintf(dot_file, "        style=invis;\n");
    fprintf(dot_file, "        \n");
    fprintf(dot_file, "        HEAD [shape=Mrecord, fillcolor=\"#8bef27\", label=\"HEAD\"];\n");
    fprintf(dot_file, "        TAIL [shape=Mrecord, fillcolor=\"#8bef27\", label=\"TAIL\"];\n");
    fprintf(dot_file, "        FREE [shape=Mrecord, fillcolor=\"#8bef27\", label=\"FREE\"];\n");
    fprintf(dot_file, "        \n");
    fprintf(dot_file, "        edge [style=invis, weight=100];\n");
    fprintf(dot_file, "        HEAD -> TAIL -> FREE;\n");
    fprintf(dot_file, "    }\n\n");


    fprintf(dot_file, "    {\n");
    fprintf(dot_file, "        rank=same;\n");

    //dump of basic elems
    fprintf(dot_file, "        node0 [label=<<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n");
    fprintf(dot_file, "              <TR><TD PORT=\"f0\" COLSPAN=\"2\"><B>sanuzel:0</B></TD></TR>\n");
    fprintf(dot_file, "              <TR><TD COLSPAN=\"2\">value:%d</TD></TR>\n", cnucok->contents[0].value);
    fprintf(dot_file, "              <TR><TD PORT=\"f1\">prev:%zu</TD>\n", cnucok->contents[0].prev);
    fprintf(dot_file, "              <TD PORT=\"f2\">next:%zu</TD></TR>\n", cnucok->contents[0].next);
    fprintf(dot_file, "              </TABLE>>, fillcolor=\"#26d1f9\"];\n");

    for (size_t i = cnucok->contents[0].next; i != 0; i = cnucok->contents[i].next) {
        fprintf(dot_file, "        node%zu [label=<<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n", i);
        fprintf(dot_file, "                <TR><TD PORT=\"f0\" COLSPAN=\"2\"><B>sanuzel:%zu</B></TD></TR>\n", i);
        fprintf(dot_file, "                <TR><TD COLSPAN=\"2\">value:%d</TD></TR>\n", cnucok->contents[i].value);
        fprintf(dot_file, "                <TR><TD PORT=\"f1\">prev:%zu</TD>\n", cnucok->contents[i].prev);
        fprintf(dot_file, "                <TD PORT=\"f2\">next:%zu</TD></TR>\n", cnucok->contents[i].next);
        fprintf(dot_file, "                </TABLE>>, fillcolor=\"#26d1f9\"];\n");
    }
    fprintf(dot_file, "\n");

    //dump of free elems
    int free = cnucok->free;
    if(cnucok->free != -1) {
        fprintf(dot_file, "        node%d [label=<<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n", free);
        fprintf(dot_file, "               <TR><TD PORT=\"f0\" COLSPAN=\"2\"><B>sanuzel:%d</B></TD></TR>\n", free);
        fprintf(dot_file, "               <TR><TD COLSPAN=\"2\">value:%d</TD></TR>\n", cnucok->contents[free].value);
        fprintf(dot_file, "               <TR><TD PORT=\"f1\">prev:%zu</TD>\n", cnucok->contents[free].prev);
        fprintf(dot_file, "               <TD PORT=\"f2\">next:%zu</TD></TR>\n", cnucok->contents[free].next);
        fprintf(dot_file, "               </TABLE>>, fillcolor=\"#f30095\"];\n");

        for (size_t i = cnucok->contents[free].next; i != free; i = cnucok->contents[i].next) {
            fprintf(dot_file, "        node%zu [label=<<TABLE BORDER=\"0\" CELLBORDER=\"1\" CELLSPACING=\"0\">\n", i);
            fprintf(dot_file, "                <TR><TD PORT=\"f0\" COLSPAN=\"2\"><B>sanuzel:%zu</B></TD></TR>\n", i);
            fprintf(dot_file, "                <TR><TD COLSPAN=\"2\">value:%d</TD></TR>\n", cnucok->contents[i].value);
            fprintf(dot_file, "                <TR><TD PORT=\"f1\">prev:%zu</TD>\n", cnucok->contents[i].prev);
            fprintf(dot_file, "                <TD PORT=\"f2\">next:%zu</TD></TR>\n", cnucok->contents[i].next);
            fprintf(dot_file, "                </TABLE>>, fillcolor=\"#f30095\"];\n");
        }
    }
    fprintf(dot_file, "    }\n\n");

    //invisible archors
    fprintf(dot_file, "        edge [style=invis, weight=100];\n");

    fprintf(dot_file, "        node0");
    for (size_t i = cnucok->contents[0].next; i != 0; i = cnucok->contents[i].next) {
        fprintf(dot_file, " -> node%zu", i);
    }
    fprintf(dot_file, ";\n");

    if(free != -1) {
        fprintf(dot_file, "        node%d", free);
        for (size_t i = cnucok->contents[free].next; i != free; i = cnucok->contents[i].next) {
            fprintf(dot_file, " -> node%zu", i);
        }
        fprintf(dot_file, ";\n");
    }

    fprintf(dot_file, "        edge [style=solid, weight=1];\n");

    //other archors
    //for cnucok
    for (size_t i = 0; i < cnucok->capacity; i++) {
        fprintf(dot_file, "    node%zu -> node%zu [color=red, dir=both];\n", i, cnucok->contents[i].next);
    }

    fprintf(dot_file, "\n");

    fprintf(dot_file, "    HEAD -> node%d [color=green];\n", cnucok->contents[0].next);
    fprintf(dot_file, "    TAIL -> node%d [color=green];\n", cnucok->contents[0].prev);
    if(free != -1)
        fprintf(dot_file, "    FREE -> node%d [color=green];\n", free);

    fprintf(dot_file, "}\n");
    fclose(dot_file);

    printf(GREEN "DOT file created: list.dot" RESET "\n");

    *file_number = create_png_n_svg(filename);
    fclose(dot_file);
}
