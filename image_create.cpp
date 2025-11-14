#include "image_create.h"

#include "include.h"

const size_t NAMESIZE = 256;

int create_png_n_svg(const char* dot_filename) {
    static int counter = 0;
    counter++;

    char* png_filename = filename_generator(counter, "list", "png");
    char* command_png = command_generator("png", (const char*)dot_filename, (const char*)png_filename);

    char* svg_filename = filename_generator(counter, "list", "svg");
    char* command_svg = command_generator("svg", (const char*)dot_filename, (const char*)svg_filename);

    system(command_png);
    printf(GREEN "SVG image created: %s" RESET "\n", png_filename);

    system(command_svg);
    printf(GREEN "PNG image created: %s" RESET "\n", svg_filename);

    return counter;
}

char* command_generator(const char* file_ext, const char* dot_filename, const char* filename) {
    char* command = (char*)calloc(NAMESIZE, sizeof(char));
    snprintf(command, NAMESIZE, "dot -T%s %s -o %s", file_ext, dot_filename, filename);
    return command;
}

char* filename_generator(int counter, const char* general_filename, const char* file_ext) {
    char* indiv_filename = (char*)calloc(NAMESIZE, sizeof(char));
    snprintf(indiv_filename, NAMESIZE, "list%d.%s", counter, file_ext);

    return indiv_filename;
}

void combine_all_svg_files(int max_counter) {
    FILE* combined = fopen("all_svg_combined.html", "w");
    if (!combined) {
        fprintf(stderr, RED "Cannot create combined HTML file" RESET "\n");
        return;
    }

    fprintf(combined, "<!DOCTYPE html>\n");
    fprintf(combined, "<html lang=\"en\">\n");
    fprintf(combined, "<head>\n");
    fprintf(combined, "    <meta charset=\"UTF-8\">\n");
    fprintf(combined, "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n");
    fprintf(combined, "    <title>List eterations</title>\n");
    fprintf(combined, "    <style>\n");
    fprintf(combined, "        body {\n");
    fprintf(combined, "            font-family: Arial, sans-serif;\n");
    fprintf(combined, "            max-width: 1200px;\n");
    fprintf(combined, "            margin: 0 auto;\n");
    fprintf(combined, "            padding: 20px;\n");
    fprintf(combined, "            background-color: #090013ff;\n");
    fprintf(combined, "        }\n");
    fprintf(combined, "        .container {\n");
    fprintf(combined, "            display: flex;\n");
    fprintf(combined, "            flex-direction: column;\n");
    fprintf(combined, "            gap: 20px;\n");
    fprintf(combined, "            margin-top: 20px;\n");
    fprintf(combined, "        }\n");
    fprintf(combined, "        .svg-item {\n");
    fprintf(combined, "            background: white;\n");
    fprintf(combined, "            padding: 0;\n");
    fprintf(combined, "            border-radius: 10px;\n");
    fprintf(combined, "            box-shadow: 0 2px 10px #000000ff;\n");
    fprintf(combined, "            text-align: center;\n");
    fprintf(combined, "        }\n");
    fprintf(combined, "        .svg-container {\n");
    fprintf(combined, "            width: 100%%;\n");
    fprintf(combined, "            height: 400px; /* Фиксированная высота для всех */\n");
    fprintf(combined, "            display: flex;\n");
    fprintf(combined, "            align-items: center;\n");
    fprintf(combined, "            justify-content: center;\n");
    fprintf(combined, "            border-radius: 10px;\n");
    fprintf(combined, "            background: #130029ff;\n");
    fprintf(combined, "            overflow: hidden;\n");
    fprintf(combined, "        }\n");
    fprintf(combined, "        .svg-object {\n");
    fprintf(combined, "            width: 100%%;\n");
    fprintf(combined, "            height: 100%%;\n");
    fprintf(combined, "            max-width: 800px; /* Максимальная ширина */\n");
    fprintf(combined, "            object-fit: contain; /* Сохраняет пропорции */\n");
    fprintf(combined, "        }\n");
    fprintf(combined, "        h1 {\n");
    fprintf(combined, "            color: #ffffffff;\n");
    fprintf(combined, "            text-align: center;\n");
    fprintf(combined, "            margin-bottom: 30px;\n");
    fprintf(combined, "        }\n");
    fprintf(combined, "    </style>\n");
    fprintf(combined, "</head>\n");
    fprintf(combined, "<body>\n");
    fprintf(combined, "    <h1>List eterations</h1>\n");

    fprintf(combined, "    <div class=\"container\">\n");

    int file_count = 0;

    for (int i = 1; i <= max_counter; i++) {
        char* filename = (char*)calloc(NAMESIZE, sizeof(char));
        snprintf(filename, NAMESIZE, "list%d.svg", i);

        FILE* svg_file = fopen(filename, "r");
        if (svg_file) {
            fprintf(combined, "        <div class=\"svg-item\">\n");
            fprintf(combined, "            <div class=\"svg-container\">\n");
            fprintf(combined, "                <object data=\"%s\" type=\"image/svg+xml\" class=\"svg-object\"></object>\n", filename);
            fprintf(combined, "            </div>\n");
            fprintf(combined, "        </div>\n");
            file_count++;
            fclose(svg_file);
        }
        free(filename);
    }

    fprintf(combined, "    </div>\n");

    // Простой счетчик файлов
    fprintf(combined, "    <div style=\"text-align: center; margin-top: 20px; color: #666;\">\n");
    fprintf(combined, "        Total SVG files: %d\n", file_count);
    fprintf(combined, "    </div>\n");

    fprintf(combined, "</body>\n");
    fprintf(combined, "</html>\n");
    fclose(combined);

    printf(GREEN "Combined HTML created: all_svg_combined.html with %d SVG files" RESET "\n", file_count);
    printf(BLUE "Open all_svg_combined.html to view all SVG files in one page" RESET "\n");
}
