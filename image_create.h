#ifndef IMAGE_CREATE_H
#define IMAGE_CREATE_H

int create_png_n_svg(const char* dot_filename);
char* command_generator(const char* file_ext, const char* dot_filename,
                        const char* filename);
char* filename_generator(int counter, const char* general_filename,
                         const char* file_ext);
void combine_all_svg_files(int max_counter);

#endif // IMAGE_CREATE_H
