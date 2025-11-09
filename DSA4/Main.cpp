#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <iostream>

// Include the C headers
extern "C" {
#include "rle.h"
#include "huffman.h"
}

#define ESC_CHAR 0x90

using namespace std;

// Function prototypes
void test_rle_compression();
void test_file_compression(const char* filename);

// Test RLE compression
void test_rle_compression() {
    cout << "=== RLE Compression Tests ===" << endl;

    // Test case 1: Data that compresses well (many repetitions)
    unsigned char well_compressed[] = "AAAAABBBBBCCCCCDDDDDEEEEEFFFFF";
    unsigned int well_len = (unsigned int)strlen((char*)well_compressed);
    unsigned char well_output[100];
    unsigned char well_decoded[100];

    int compressed_len = RLE_Encode(well_compressed, well_len, well_output, 100, ESC_CHAR);

    if (compressed_len > 0) {
        int decoded_len = RLE_Decode(well_output, (unsigned int)compressed_len, well_decoded, 100, ESC_CHAR);

        cout << "Well-compressed data:" << endl;
        cout << "Original: " << well_compressed << endl;
        cout << "Original size: " << well_len << " bytes" << endl;
        cout << "Compressed size: " << compressed_len << " bytes" << endl;
        cout << "Compression ratio: " << (1.0 - (float)compressed_len / well_len) * 100 << "%" << endl;
        cout << "Decoded correctly: " << (memcmp(well_compressed, well_decoded, well_len) == 0 ? "Yes" : "No") << endl;
    }
    else {
        cout << "Compression failed for well-compressed data" << endl;
    }
    cout << endl;

    // Test case 2: Data that doesn't compress well (no repetitions)
    unsigned char poor_compressed[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    unsigned int poor_len = (unsigned int)strlen((char*)poor_compressed);
    unsigned char poor_output[100];
    unsigned char poor_decoded[100];

    compressed_len = RLE_Encode(poor_compressed, poor_len, poor_output, 100, ESC_CHAR);

    if (compressed_len > 0) {
        int decoded_len = RLE_Decode(poor_output, (unsigned int)compressed_len, poor_decoded, 100, ESC_CHAR);

        cout << "Poorly-compressed data:" << endl;
        cout << "Original: " << poor_compressed << endl;
        cout << "Original size: " << poor_len << " bytes" << endl;
        cout << "Compressed size: " << compressed_len << " bytes" << endl;
        cout << "Compression ratio: " << (1.0 - (float)compressed_len / poor_len) * 100 << "%" << endl;
        cout << "Decoded correctly: " << (memcmp(poor_compressed, poor_decoded, poor_len) == 0 ? "Yes" : "No") << endl;
    }
    else {
        cout << "Compression failed for poorly-compressed data" << endl;
    }
    cout << endl;
}

// Test file compression with both RLE and Huffman
void test_file_compression(const char* filename) {
    cout << "Testing file: " << filename << endl;

    FILE* file = fopen(filename, "rb");
    if (!file) {
        cout << "Cannot open file: " << filename << endl;
        return;
    }

    // Get file size
    fseek(file, 0, SEEK_END);
    long file_size = ftell(file);
    fseek(file, 0, SEEK_SET);

    if (file_size <= 0) {
        cout << "Empty file or error reading file size" << endl;
        fclose(file);
        return;
    }

    // Allocate memory for file content
    unsigned char* file_data = (unsigned char*)malloc((size_t)file_size);
    if (!file_data) {
        cout << "Memory allocation failed" << endl;
        fclose(file);
        return;
    }

    // Read file content
    size_t bytes_read = fread(file_data, 1, (size_t)file_size, file);
    fclose(file);

    if (bytes_read != (size_t)file_size) {
        cout << "Error reading file" << endl;
        free(file_data);
        return;
    }

    // Test RLE compression
    unsigned char* rle_compressed = (unsigned char*)malloc((size_t)file_size * 2);
    int rle_compressed_size = RLE_Encode(file_data, (unsigned int)file_size, rle_compressed, (unsigned int)file_size * 2, ESC_CHAR);

    if (rle_compressed_size > 0) {
        cout << "RLE Compression:" << endl;
        cout << "  Original size: " << file_size << " bytes" << endl;
        cout << "  Compressed size: " << rle_compressed_size << " bytes" << endl;
        cout << "  RLE Compression ratio: " << (1.0 - (float)rle_compressed_size / file_size) * 100 << "%" << endl;
    }
    else {
        cout << "RLE Compression failed" << endl;
    }

    // Test Huffman compression
    unsigned char* huff_compressed = (unsigned char*)malloc((size_t)file_size + 384);
    int huff_compressed_size = Huffman_Compress(file_data, huff_compressed, (unsigned int)file_size);

    if (huff_compressed_size > 0) {
        cout << "Huffman Compression:" << endl;
        cout << "  Original size: " << file_size << " bytes" << endl;
        cout << "  Compressed size: " << huff_compressed_size << " bytes" << endl;
        cout << "  Huffman Compression ratio: " << (1.0 - (float)huff_compressed_size / file_size) * 100 << "%" << endl;
    }
    else {
        cout << "Huffman Compression failed" << endl;
    }

    free(file_data);
    free(rle_compressed);
    free(huff_compressed);
    cout << endl;
}

int main() {
    cout << "=== Compression Algorithm Testing ===" << endl << endl;

    // Test RLE compression with sample data
    test_rle_compression();

    // Test file compression
    cout << "=== File Compression Tests ===" << endl;

    // Test with this source file
    test_file_compression("main.cpp");

    // Test Huffman file compression interface
    cout << "=== Huffman File Compression Test ===" << endl;
    huffman_compress_file("main.cpp", "main.cpp.huff");

    cout << endl << "=== Program completed ===" << endl;
    return 0;
}