#ifndef BUFREAD_H
#define BUFREAD_H

#include <stdio.h>
#include <stdint.h>
#include <stdbool.h>
#include <stdlib.h>
#include <string.h>

#define STD_BUFSIZE 1024

typedef int8_t i8;
typedef int16_t i16;
typedef int32_t i32;
typedef int64_t i64;

typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;
typedef uint64_t u64;

typedef float f32;
typedef double f64;

typedef i8 b8;
typedef i32 b32;

typedef struct {
  u64 bufsize;  
  char* buf;
  FILE* file;
  b8 done;
} BufReader;

BufReader* NewBufReader(const char*, u64);
u64 ReadToBuf(BufReader*);
b8 IsEOF(BufReader*);
b8 ReadLine(BufReader*);
void CloseBufReader(BufReader*);

#endif
