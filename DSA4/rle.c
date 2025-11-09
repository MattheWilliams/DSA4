#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "rle.h"

/*************************************************************************
*                           INTERNAL FUNCTIONS                           *
*************************************************************************/


/*************************************************************************
* _RLE_WriteRep() - Encode a repetition of 'symbol' repeated 'count'
* times.
*************************************************************************/

static void _RLE_WriteRep(unsigned char* out, unsigned int* outpos,
    unsigned char marker, unsigned char symbol, unsigned int count)
{
    unsigned int i, idx;

    idx = *outpos;
    if (count <= 3)
    {
        if (symbol == marker)
        {
            out[idx++] = marker;
            out[idx++] = count - 1;
        }
        else
        {
            for (i = 0; i < count; ++i)
            {
                out[idx++] = symbol;
            }
        }
    }
    else
    {
        out[idx++] = marker;
        --count;
        if (count >= 128)
        {
            out[idx++] = (count >> 8) | 0x80;
        }
        out[idx++] = count & 0xff;
        out[idx++] = symbol;
    }
    *outpos = idx;
}


/*************************************************************************
* _RLE_WriteNonRep() - Encode a non-repeating symbol, 'symbol'. 'marker'
* is the marker symbol, and special care has to be taken for the case
* when 'symbol' == 'marker'.
*************************************************************************/

static void _RLE_WriteNonRep(unsigned char* out, unsigned int* outpos,
    unsigned char marker, unsigned char symbol)
{
    unsigned int idx;

    idx = *outpos;
    if (symbol == marker)
    {
        out[idx++] = marker;
        out[idx++] = 0;
    }
    else
    {
        out[idx++] = symbol;
    }
    *outpos = idx;
}



/*************************************************************************
*                            PUBLIC FUNCTIONS                            *
*************************************************************************/


/*************************************************************************
* RLE_Compress() - Compress a block of data using an RLE coder.
*  in     - Input (uncompressed) buffer.
*  out    - Output (compressed) buffer. This buffer must be 0.4% larger
*           than the input buffer, plus one byte.
*  insize - Number of input bytes.
* The function returns the size of the compressed data.
*************************************************************************/

int RLE_Compress(unsigned char* in, unsigned char* out,
    unsigned int insize)
{
    unsigned char byte1, byte2, marker;
    unsigned int  inpos, outpos, count, i, histogram[256];

    /* Do we have anything to compress? */
    if (insize < 1)
    {
        return 0;
    }

    /* Create histogram */
    for (i = 0; i < 256; ++i)
    {
        histogram[i] = 0;
    }
    for (i = 0; i < insize; ++i)
    {
        ++histogram[in[i]];
    }

    /* Find the least common byte, and use it as the repetition marker */
    marker = 0;
    for (i = 1; i < 256; ++i)
    {
        if (histogram[i] < histogram[marker])
        {
            marker = i;
        }
    }

    /* Remember the repetition marker for the decoder */
    out[0] = marker;
    outpos = 1;

    /* Start of compression */
    byte1 = in[0];
    inpos = 1;
    count = 1;

    /* Are there at least two bytes? */
    if (insize >= 2)
    {
        byte2 = in[inpos++];
        count = 2;

        /* Main compression loop */
        do
        {
            if (byte1 == byte2)
            {
                /* Do we meet only a sequence of identical bytes? */
                while ((inpos < insize) && (byte1 == byte2) &&
                    (count < 32768))
                {
                    byte2 = in[inpos++];
                    ++count;
                }
                if (byte1 == byte2)
                {
                    _RLE_WriteRep(out, &outpos, marker, byte1, count);
                    if (inpos < insize)
                    {
                        byte1 = in[inpos++];
                        count = 1;
                    }
                    else
                    {
                        count = 0;
                    }
                }
                else
                {
                    _RLE_WriteRep(out, &outpos, marker, byte1, count - 1);
                    byte1 = byte2;
                    count = 1;
                }
            }
            else
            {
                /* No, then don't handle the last byte */
                _RLE_WriteNonRep(out, &outpos, marker, byte1);
                byte1 = byte2;
                count = 1;
            }
            if (inpos < insize)
            {
                byte2 = in[inpos++];
                count = 2;
            }
        } while ((inpos < insize) || (count >= 2));
    }

    /* One byte left? */
    if (count == 1)
    {
        _RLE_WriteNonRep(out, &outpos, marker, byte1);
    }

    return outpos;
}


/*************************************************************************
* RLE_Uncompress() - Uncompress a block of data using an RLE decoder.
*  in      - Input (compressed) buffer.
*  out     - Output (uncompressed) buffer. This buffer must be large
*            enough to hold the uncompressed data.
*  insize  - Number of input bytes.
*************************************************************************/

void RLE_Uncompress(unsigned char* in, unsigned char* out,
    unsigned int insize)
{
    unsigned char marker, symbol;
    unsigned int  i, inpos, outpos, count;

    /* Do we have anything to uncompress? */
    if (insize < 1)
    {
        return;
    }

    /* Get marker symbol from input stream */
    inpos = 0;
    marker = in[inpos++];

    /* Main decompression loop */
    outpos = 0;
    do
    {
        symbol = in[inpos++];
        if (symbol == marker)
        {
            /* We had a marker byte */
            count = in[inpos++];
            if (count <= 2)
            {
                /* Counts 0, 1 and 2 are used for marker byte repetition
                   only */
                for (i = 0; i <= count; ++i)
                {
                    out[outpos++] = marker;
                }
            }
            else
            {
                if (count & 0x80)
                {
                    count = ((count & 0x7f) << 8) + in[inpos++];
                }
                symbol = in[inpos++];
                for (i = 0; i <= count; ++i)
                {
                    out[outpos++] = symbol;
                }
            }
        }
        else
        {
            /* No marker, plain copy */
            out[outpos++] = symbol;
        }
    } while (inpos < insize);
}

/*************************************************************************
* New byte-oriented RLE functions with overflow protection
*************************************************************************/

int RLE_Encode(unsigned char* in, unsigned int inlen,
    unsigned char* out, unsigned int outlen,
    unsigned char esc) {
    if (inlen == 0) return 0;
    if (outlen == 0) return -1;

    unsigned int inpos = 0, outpos = 0;

    while (inpos < inlen) {
        unsigned char current = in[inpos];
        unsigned int count = 1;

        // Count consecutive identical bytes
        while (inpos + count < inlen && in[inpos + count] == current && count < 255) {
            count++;
        }

        // Check if we should use RLE encoding
        if (count > 3 || current == esc) {
            // Use RLE encoding - need 3 bytes in output
            if (outpos + 3 > outlen) {
                return -1; // Output buffer overflow
            }

            out[outpos++] = esc;
            out[outpos++] = (unsigned char)count;
            out[outpos++] = current;
            inpos += count;
        }
        else {
            // Copy literal bytes
            for (unsigned int i = 0; i < count; i++) {
                if (outpos >= outlen) {
                    return -1; // Output buffer overflow
                }
                out[outpos++] = current;
            }
            inpos += count;
        }
    }

    return (int)outpos;
}

int RLE_Decode(unsigned char* in, unsigned int inlen,
    unsigned char* out, unsigned int outlen,
    unsigned char esc) {
    if (inlen == 0) return 0;
    if (outlen == 0) return -1;

    unsigned int inpos = 0, outpos = 0;

    while (inpos < inlen && outpos < outlen) {
        unsigned char current = in[inpos++];

        if (current == esc && inpos < inlen) {
            // Potential RLE encoded sequence
            unsigned int count = in[inpos++];

            if (inpos < inlen) {
                unsigned char value = in[inpos++];

                // Check for output buffer overflow
                if (outpos + count > outlen) {
                    return -1; // Output buffer overflow
                }

                // Write the repeated bytes
                for (unsigned int i = 0; i < count; i++) {
                    out[outpos++] = value;
                }
            }
            else {
                // Malformed input - ESC at end without complete sequence
                if (outpos < outlen) {
                    out[outpos++] = current;
                }
                if (inpos - 1 < inlen && outpos < outlen) {
                    out[outpos++] = (unsigned char)count;
                }
            }
        }
        else {
            // Literal byte
            if (outpos < outlen) {
                out[outpos++] = current;
            }
            else {
                return -1; // Output buffer overflow
            }
        }
    }

    return (int)outpos;
}