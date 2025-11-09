#ifndef _huffman_h_
#define _huffman_h_

#ifdef __cplusplus
extern "C" {
#endif

	/*************************************************************************
	* Function prototypes
	*************************************************************************/

	int Huffman_Compress(unsigned char* in, unsigned char* out, unsigned int insize);
	void Huffman_Uncompress(unsigned char* in, unsigned char* out, unsigned int insize, unsigned int outsize);

	/*************************************************************************
	* File wrapper functions
	*************************************************************************/

	void huffman_compress_file(const char* input_file, const char* output_file);
	void huffman_decompress_file(const char* input_file, const char* output_file, unsigned long original_size);

#ifdef __cplusplus
}
#endif

#endif /* _huffman_h_ */