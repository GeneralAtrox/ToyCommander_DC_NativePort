/* S38: whole-file streams (engine library). Lib_StreamOpen reads a file into memory (or wraps a caller
 * buffer) as a LibStream (sdk_lib.h); Lib_StreamRead copies from the read position; Lib_StreamClose saves a
 * write-mode stream back to its file and frees the data it owns. */
#ifndef S38_H
#define S38_H

/* Lib_StreamOpen modes (LibStream.pos_110). */
#define LIB_STREAM_READ 0
#define LIB_STREAM_WRITE 1
#define LIB_STREAM_DEFAULT_WRITE_BYTES 50000u /* buffer allocated for a write stream given no size */

#endif
