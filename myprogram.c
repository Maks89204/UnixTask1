#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/stat.h>

#define BLOCK 4096

int is_zero(char *buf, int len) {
    int i;
    for (i = 0; i < len; i++) {
        if (buf[i] != 0) {
            return 0;
        }
    }
    return 1;
}

int main(int argc, char *argv[]) {
    int bs = BLOCK;
    int fd_in, fd_out;
    char *buf;
    int bytes;
    int total = 0;
    char *in_name = NULL;
    char *out_name = NULL;
    int i;
    struct stat st;

    for (i = 1; i < argc; i++) {
        if (strcmp(argv[i], "-b") == 0 && i + 1 < argc) {
            bs = atoi(argv[i + 1]);
            if (bs <= 0) {
                printf("Размер блока сделать больше 0\n");
                return 1;
            }
            i++;
        }
    }

    if (argc == 2) {
        fd_in = 0;
        out_name = argv[1];
    } else if (argc == 3) {
        in_name = argv[1];
        out_name = argv[2];
    } else if (argc == 4 && strcmp(argv[1], "-b") == 0) {
        fd_in = 0;
        out_name = argv[3];
    } else if (argc == 5 && strcmp(argv[1], "-b") == 0) {
        in_name = argv[3];
        out_name = argv[4];
    } else {
        printf("Использование: %s [-b N] [вход] выход\n", argv[0]);
        return 1;
    }

    if (in_name != NULL) {
        fd_in = open(in_name, O_RDONLY);
        if (fd_in < 0) {
            printf("Ошибка открытия %s\n", in_name);
            return 1;
        }
    }

    fd_out = open(out_name, O_WRONLY | O_CREAT | O_TRUNC, 0644);
    if (fd_out < 0) {
        printf("Ошибка создания %s\n", out_name);
        if (in_name != NULL) close(fd_in);
        return 1;
    }

    buf = malloc(bs);
    if (buf == NULL) {
        printf("Ошибка памяти\n");
        close(fd_in);
        close(fd_out);
        return 1;
    }

    while (1) {
        bytes = read(fd_in, buf, bs);
        if (bytes <= 0) break;
        
        if (is_zero(buf, bytes)) {
            lseek(fd_out, bytes, SEEK_CUR);
        } else {
            write(fd_out, buf, bytes);
        }
        total += bytes;
    }

    ftruncate(fd_out, total);
    
    fstat(fd_out, &st);
    printf("%s: логический=%d байт, физический=%ld байт\n", 
           out_name, total, st.st_blocks * 512);
    
    free(buf);
    close(fd_in);
    close(fd_out);
    return 0;
}
