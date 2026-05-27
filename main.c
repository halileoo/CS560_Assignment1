#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int initial_buffer_size = 5;

char* add_text_to_array(char* arr, const char* to_add, int* max_size) {
    int current_len = strlen(arr);
    int input_len = strlen(to_add);

    if (current_len + input_len + 1 > *max_size) {
        int new_capacity = current_len + input_len + 20;
        char* new_arr = malloc(new_capacity);

        strcpy(new_arr, arr);
        free(arr);

        arr = new_arr;
        *max_size = new_capacity;

        printf("added space\n");
    }

    strcat(arr, to_add);
    return arr;
}

char* get_input(char* to_write, int max_size) {
    char* inp = fgets(to_write, max_size, stdin);
    if (inp != NULL) {
        to_write[strcspn(to_write, "\n")] = '\0';
    }

    return inp;
}

int check_file(char* filename) {
    FILE* fptr;
    fptr = fopen(filename, "r");
    if (fptr == NULL) {
        return 0;
    }
    fclose(fptr);
    return 1;
}

int main(void) {
    char* buffer = malloc(initial_buffer_size * sizeof(char));
    buffer[0] = '\0';

    while (1) {
        int choice;

        printf("enter command\n>");
        if (scanf("%d", &choice) != 1) {
            printf("unknown command.\n\n");
            while (getchar() != '\n');
            continue;
        }

        while (getchar() != '\n');
        switch (choice) {
            case 1: {
                char temp_input[100];
                printf("enter text to append\n>");

                if (get_input(temp_input, sizeof(temp_input)) != NULL) {
                    buffer = add_text_to_array(buffer, temp_input, &initial_buffer_size);
                    printf("text appended successfully!\n\n");
                }
                printf("%s\n", buffer);
                break;
            }

            case 2:
                buffer = add_text_to_array(buffer, "\n", &initial_buffer_size);
                printf("started new line!\n\n");
                break;


            case 3: {
                if (strlen(buffer) == 0) {
                    printf("buffer is empty!\n");
                    break;
                }

                FILE *fptr;
                char filename[50];

                printf("enter filename\n>");

                get_input(filename, sizeof(filename));

                if (check_file(filename) == 0) {
                    printf("no such file\n");
                    break;
                }

                fptr = fopen(filename, "w");
                fprintf(fptr, "%s", buffer);
                fclose(fptr);
                buffer[0] = '\0';

                printf("text was written to file %s\n", filename);
                break;
            }

            case 4: {
                FILE *fptr;
                char filename[50];
                char temp_line[100];

                printf("enter filename\n>");
                get_input(filename, sizeof(filename));

                if (check_file(filename) == 0) {
                    printf("no such file\n");
                    break;
                }

                fptr = fopen(filename, "r");
                buffer[0] = '\0';

                while (fgets(temp_line, sizeof(temp_line), fptr) != NULL) {
                    buffer = add_text_to_array(buffer, temp_line, &initial_buffer_size);
                }
                fclose(fptr);

                if (strlen(buffer) == 0) {
                    printf("file is empty!\n");
                    break;
                }

                printf("loaded text from file, current text:\n%s\n\n", buffer);
                break;
            }

            case 5:
                if (strlen(buffer) == 0) {
                    printf("buffer is empty!\n");
                    break;
                }
                printf("current text:\n%s\n", buffer);
                break;

            case 6: {
                char input[50];
                char text_to_insert[100];
                int target_line = 1;
                int target_char_idx = 0;

                printf("enter line and index\n>");
                if (fgets(input, sizeof(input), stdin) != NULL) {
                    if (sscanf(input, "%d %d", &target_line, &target_char_idx) != 2) {
                        printf("invalid format\n\n");
                        break;
                    }
                }

                int abs_idx = 0;
                int current_line = 0;

                while (buffer[abs_idx] != '\0' && current_line < target_line) {
                    if (buffer[abs_idx] == '\n') {
                        current_line++;
                    }
                    abs_idx++;
                }

                int line_char_count = 0;
                while (buffer[abs_idx] != '\0' && buffer[abs_idx] != '\n' && line_char_count < target_char_idx) {
                    abs_idx++;
                    line_char_count++;
                }

                if (current_line < target_line || line_char_count < target_char_idx) {
                    printf("out of range!\n\n");
                    break;
                }

                printf("enter text to insert\n>");
                get_input(text_to_insert, sizeof(text_to_insert));

                int current_len = strlen(buffer);
                int insert_len = strlen(text_to_insert);

                if (current_len + insert_len + 1 > initial_buffer_size) {
                    int new_capacity = current_len + insert_len + 20;
                    char* new_arr = malloc(new_capacity);

                    strncpy(new_arr, buffer, abs_idx);
                    new_arr[abs_idx] = '\0';

                    strcat(new_arr, text_to_insert);

                    strcat(new_arr, buffer + abs_idx);

                    free(buffer);
                    buffer = new_arr;
                    initial_buffer_size = new_capacity;

                } else {
                    for (int i = current_len; i >= abs_idx; i--) {
                        buffer[i + insert_len] = buffer[i];
                    }
                    for (int i = 0; i < insert_len; i++) {
                        buffer[abs_idx + i] = text_to_insert[i];
                    }
                }

                printf("text inserted successfully!\n\n");
                printf("%s\n", buffer);
                break;
            }
                
            case 7: {
                char text_to_find[50];

                printf("enter text to search\n>");
                if (get_input(text_to_find, sizeof(text_to_find)) == NULL || strlen(text_to_find) == 0) {
                    printf("none\n\n");
                    break;
                }

                int buffer_len = strlen(buffer);
                int find_len = strlen(text_to_find);
                int found_any = 0;

                printf("text found at: ");

                int current_line = 0;
                int current_line_idx = -1;

                for (int i = 0; i < buffer_len; i++) {
                    current_line_idx++;

                    if (buffer[i] == '\n') {
                        current_line++;
                        current_line_idx = -1;
                        continue;
                    }

                    if (buffer[i] == text_to_find[0]) {
                        int j = 0;
                        while (j < find_len && (i + j) < buffer_len && buffer[i + j] == text_to_find[j]) {
                            j++;
                        }

                        if (j == find_len) {
                            printf("%d %d, ", current_line, current_line_idx);
                            found_any = 1;
                        }
                    }
                }

                if (!found_any) {
                    printf("none");
                }
                printf("\n\n");
                break;
            }

            case 0:
                printf("exiting program.\n");
                free(buffer);
                return 0;

            default:
                printf("unknown command.\n\n");
                break;
        }
    }
}