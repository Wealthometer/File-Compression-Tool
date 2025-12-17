#ifndef COMPRESSOR_H
#define COMPRESSOR_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// Huffman Tree Node Structure
typedef struct HuffmanNode {
    unsigned char data;
    unsigned freq;
    struct HuffmanNode *left, *right;
} HuffmanNode;

// Min-Heap Structure
typedef struct MinHeap {
    unsigned size;
    unsigned capacity;
    HuffmanNode** array;
} MinHeap;

// Compression header structure
typedef struct CompressHeader {
    unsigned char magic[4];      // Magic number "HUFF"
    unsigned original_size;      // Original file size
    unsigned compressed_size;    // Compressed data size
    unsigned tree_size;         // Huffman tree size
    unsigned char padding;       // Padding information
} CompressHeader;

// Function declarations
HuffmanNode* createNode(unsigned char data, unsigned freq);
MinHeap* createMinHeap(unsigned capacity);
void swapNodes(HuffmanNode** a, HuffmanNode** b);
void minHeapify(MinHeap* minHeap, int idx);
HuffmanNode* extractMin(MinHeap* minHeap);
void insertMinHeap(MinHeap* minHeap, HuffmanNode* node);
void buildMinHeap(MinHeap* minHeap);
MinHeap* createAndBuildMinHeap(unsigned char data[], unsigned freq[], int size);
HuffmanNode* buildHuffmanTree(unsigned char data[], unsigned freq[], int size);
void generateCodes(HuffmanNode* root, char* code, int top, char** huffmanCodes);
void freeHuffmanTree(HuffmanNode* root);
void writeBit(FILE* output, unsigned char bit, unsigned char* bitBuffer, unsigned char* bitCount);
void flushBits(FILE* output, unsigned char* bitBuffer, unsigned char* bitCount);
int compressFile(const char* inputFile, const char* outputFile);
int decompressFile(const char* inputFile, const char* outputFile);
void saveHuffmanTree(HuffmanNode* root, FILE* output, unsigned* treeSize);
HuffmanNode* readHuffmanTree(FILE* input, unsigned* treeSize);
void printHelp();

#endif // COMPRESSOR_H
