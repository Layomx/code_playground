#include <sys/stat.h>
#include <fcntl.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define BUF_SIZE 1024

int main(int argc, char *argv[]) {
    int outputFd, opt;
    int openFlags;
    mode_t filePerms;
    ssize_t numRead;
    char buf[BUF_SIZE];
    int appendMode = 0;

    // Procesamiento de opciones con getopt()
    while ((opt = getopt(argc, argv, "a")) != -1) {
        switch (opt) {
            case 'a': appendMode = 1; break;
            default: exit(EXIT_FAILURE);
        }
    }

    // Configuracion de flags para apertura
    // O_CREAT: Crea el archivo si no existe
    // O_WRONLY: Abre el archivo solo para escritura
    openFlags = O_CREAT | O_WRONLY;
    if (appendMode) {
        openFlags |= O_APPEND; // Anadir al final del archivo
    } else {
        openFlags |= O_TRUNC; // Trunca el archivo a cero si ya existe
    }

    // Permisos rw-rw-rw 
    filePerms = S_IRUSR | S_IWUSR | S_IRGRP | S_IWGRP |
                S_IROTH | S_IWOTH;

    // Abrir el archivo destino
    if (optind >= argc) {
        fprintf(stderr, "Uso: %s [-a] archivo\n", argv[0]);
        exit(EXIT_FAILURE);
    }

    outputFd = open(argv[optind], openFlags, filePerms);
    if (outputFd == -1) {
        perror("Error al abrir el archivo");
        exit(EXIT_FAILURE);
    }

    
    // Bucle de transferencia
    while ((numRead = read(STDIN_FILENO, buf, BUF_SIZE)) > 0) {
        if (write(STDOUT_FILENO, buf, numRead) != numRead) {
            perror("Error al escribir en stdout");
            exit(EXIT_FAILURE);
        }

        if (write(outputFd, buf, numRead) != numRead) {
            perror("Error al escribir en el archivo");
            exit(EXIT_FAILURE);
        }

    }

    if (numRead == -1) {
        perror("Error al leer de stdin");
        exit(EXIT_FAILURE);
    }

    // Limpieza
    if (close(outputFd) == -1) {
        perror("Error al cerrar el archivo");
        exit(EXIT_FAILURE);
    }

    exit(EXIT_SUCCESS);
}


