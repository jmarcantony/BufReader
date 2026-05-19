#include "bufread.h"

int main(int argc, char** argv) {
  if (argc < 2) {
    printf("Provide 1 filename to read\n");
    return 1;
  }
  char* filename = argv[1];
  BufReader* br = NewBufReader(filename, 20);
  if (!br) return EXIT_FAILURE;
  while (!IsEOF(br)) {
    b8 done = ReadLine(br);
    if (done) {
      printf("|%s|\n", br->buf);
    } else {
      printf("|");
      printf("%s", br->buf);
      while (!IsEOF(br)) {
        done = ReadLine(br);
        printf("%s", br->buf);
        if (done) break;
      }
      printf("|\n");
    } 
  }
  CloseBufReader(br);
  return 0;
}
