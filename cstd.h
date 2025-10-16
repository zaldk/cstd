#include <stdint.h>
typedef uint8_t  u8, byte;  /* unsigned char */
typedef uint16_t u16; /* unsigned short int */
typedef uint32_t u32; /* unsigned int */
typedef uint64_t u64; /* unsigned long long int */
typedef int8_t   i8;  /* signed char */
typedef int16_t  i16; /* signed short int */
typedef int32_t  i32; /* signed int */
typedef int64_t  i64; /* signed long long int */
typedef float    f32;
typedef double   f64;

#define size(X) ((u64)sizeof(X))
void mset(void* dst, u64 length, u8 value);
void mcpy(void* dst, void* src, u64 length);
i8 mcmp(void* dst, void* src, u64 length);

#define CSTD_IMPLEMENTATION
#ifdef CSTD_IMPLEMENTATION

void mset(void* dst, u64 length, u8 value) {
    u8* dst_bytes = (u8*)dst;
    for (u64 i = 0; i < length; i += 1) {
        *(dst_bytes + i) = value;
    }
}

void mcpy(void* dst, void* src, u64 length) {
    u8* dst_bytes = (u8*)dst;
    u8* src_bytes = (u8*)src;
    for (u64 i = 0; i < length; i += 1) {
        *(dst_bytes + i) = *(src_bytes + i);
    }
}

/* returns:
     0 if `dst` and `src` are equal
     1 if `dst` and `src` are not equal
    -1 if dst is null
    -2 if src is null
    -3 if length is 0
*/
i8 mcmp(void* dst, void* src, u64 length) {
    if (dst == NULL) return -1;
    if (src == NULL) return -2;
    if (length == 0) return -3;
    u8* dst_bytes = (u8*)dst;
    u8* src_bytes = (u8*)src;
    for (u64 i = 0; i < length; i += 1) {
        if (*(dst_bytes + i) != *(src_bytes + i)) {
            return 1;
        }
    }
    return 0;
}

#endif /* CSTD_IMPLEMENTATION */
