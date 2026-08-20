#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {



    if (argc < 2) {
        printf("Использование: %s <файл>\n", argv[0]);
        return 1;
    }

    size_t capacity = 4096;

    char *buffer = malloc(capacity);

    if (buffer == NULL) {
        perror("malloc");
        return 1;
    }

    int fd = open(argv[1], O_RDONLY);

    if (fd == -1) {
        perror("Ошибка открытия");
        free(buffer);
        return 1;
    }

    ssize_t bytes_read;

    while ((bytes_read = read(fd, buffer, capacity)) > 0) {

        ssize_t total_written = 0;

        while (total_written < bytes_read) {

            ssize_t bytes_written = write(
                STDOUT_FILENO,
                buffer + total_written,
                bytes_read - total_written
            );

            if (bytes_written == -1) {
                perror("Ошибка записи");

                free(buffer);
                close(fd);

                return 1;
            }

            

            total_written += bytes_written;
        }
    }

    if (bytes_read == -1) {
        perror("Ошибка чтения");
    }

    free(buffer);
    close(fd);


    return bytes_read == -1 ? 1 : 0;


}
