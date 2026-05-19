#include "bufread.h"

BufReader* NewBufReader(const char* filename, u64 bufsize) {
  BufReader* b = (BufReader*)malloc(sizeof(BufReader));

  if (!b) {
    perror("Failed to allocate memory for BufReader");
    return NULL;
  }

  char* buf = (char*)malloc(sizeof(char)*bufsize);

  if (!buf) {
    free(b);
    perror("Failed to allocate buffer");
    return NULL;
  }

  FILE* f = fopen(filename, "r");

  if (!f){
    free(b);
    free(buf);
    perror("Failed to open file");
    return NULL;
  }

  b->bufsize = bufsize;
  b->buf = buf;
  b->file = f;
  b->done = false;

  return b;
}

u64 ReadToBuf(BufReader* b) {
  u64 s = fread(b->buf, sizeof(b->buf[0]), b->bufsize, b->file); 
  if (s < b->bufsize-1) {
    b->buf[s] = '\0';
    b->done = true;
  }
  return s;
}

b8 IsEOF(BufReader* b) {
  return feof(b->file) || b->done;
}

b8 ReadLine(BufReader* b) {
  i32 c;
  int z = 0;
  b8 found = false;
  memset(b->buf, 0, b->bufsize);
  while ((c = fgetc(b->file)) != EOF && z < b->bufsize) {
    if (c == '\n'){
      found = true;
      break;
    }
    b->buf[z] = c;
    z++;
  }
  if (c == EOF || z == 0) b->done = true;
  if (z < b->bufsize-1) {
    b->buf[z] = '\0';
  }
  return found;
}

void CloseBufReader(BufReader* b) {
  fclose(b->file);
  free(b->buf);
  free(b);
}
