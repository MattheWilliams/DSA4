#ifndef _rle_h_
#define _rle_h_

#ifdef __cplusplus
extern "C" {
#endif

    // Original RLE functions (from provided rle.c)
    int RLE_Compress(unsigned char* in, unsigned char* out, unsigned int insize);
    void RLE_Uncompress(unsigned char* in, unsigned char* out, unsigned int insize);

    // New byte-oriented RLE functions
    int RLE_Encode(unsigned char* in, unsigned int inlen,
        unsigned char* out, unsigned int outlen,
        unsigned char esc);
    int RLE_Decode(unsigned char* in, unsigned int inlen,
        unsigned char* out, unsigned int outlen,
        unsigned char esc);

#ifdef __cplusplus
}
#endif

#endif /* _rle_h_ */