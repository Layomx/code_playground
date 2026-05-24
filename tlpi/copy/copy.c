#define _GNU_SOURCE

#include <fcntl.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>

#define BUFFER_SIZE 4096

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "Uso: %s origen destino\n", argv[0]); 
        exit(EXIT_FAILURE);
    }

    int srcFd = open(argv[1], O_RDONLY);
    if (srcFd == -1) { perror("Error origen"); exit(EXIT_FAILURE); }

    int dstFd = open(argv[2], O_WRONLY | O_CREAT | O_TRUNC, 0666);
    if (dstFd == -1) { perror("Error destino"); exit(EXIT_FAILURE); }

    off_t currentOffset = 0;
    off_t dataOffset, holeOffset;
    ssize_t numRead;
    char buffer[BUFFER_SIZE];

    
    while (1) {
        dataOffset = lseek(srcFd, currentOffset, SEEK_DATA);
        if (dataOffset == -1) {
            if (errno == ENXIO) break; 
            perror("lseek SEEK_DATA"); break;
        }

        holeOffset = lseek(srcFd, dataOffset, SEEK_HOLE);
        if (holeOffset == -1) { perror("lseek SEEK_HOLE"); break; }

        if (lseek(dstFd, dataOffset, SEEK_SET) == -1) {
            perror("lseek destino"); break;
        }

        if (lseek(srcFd, dataOffset, SEEK_SET) == -1) {
            perror("lseek reset src"); break;
        }

        off_t bytesToRead = holeOffset - dataOffset;
        while (bytesToRead > 0) {
            ssize_t toRead = (bytesToRead < BUFFER_SIZE) ? (ssize_t) bytesToRead : BUFFER_SIZE;
            numRead = read(srcFd, buffer, toRead);
            if (numRead <= 0) break;

            if (write(dstFd, buffer, numRead) != numRead) {
                perror("Error escribiendo destino");
                exit(EXIT_FAILURE);
            }
            bytesToRead -= numRead;
        }
        currentOffset = holeOffset; 
    }

    // Asegura que el tamaño del archivo destino sea el mismo que el origen
    struct stat st;
    fstat(srcFd, &st);
    ftruncate(dstFd, st.st_size);

    close(srcFd);
    close(dstFd);
    return 0;
}
