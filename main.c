#include "compressor.h"
#include <stdio.h>
#include <string.h>

int main(int argc, char* argv[]) {
    if (argc < 2) {
        printHelp();
        return 1;
    }

    if (strcmp(argv[1], "compress") == 0) {
        if (argc != 4) {
            printf("Usage: %s compress <input_file> <output_file>\n", argv[0]);
            return 1;
        }
        return compressFile(argv[2], argv[3]);
    }
    else if (strcmp(argv[1], "decompress") == 0) {
        if (argc != 4) {
            printf("Usage: %s decompress <input_file> <output_file>\n", argv[0]);
            return 1;
        }
        return decompressFile(argv[2], argv[3]);
    }
    else if (strcmp(argv[1], "help") == 0 || strcmp(argv[1], "--help") == 0 || strcmp(argv[1], "-h") == 0) {
        printHelp();
        return 0;
    }
    else if (strcmp(argv[1], "version") == 0 || strcmp(argv[1], "--version") == 0 || strcmp(argv[1], "-v") == 0) {
        printf("File Compression Tool v1.0\n");
        printf("Using Huffman Coding Algorithm\n");
        return 0;
    }
    else {
        printf("Error: Unknown command '%s'\n\n", argv[1]);
        printHelp();
        return 1;
    }

    return 0;
}
