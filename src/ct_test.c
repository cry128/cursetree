#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "term.h"

int main(void) {
  struct ct_term *const term;
  int retv = OK;
  
  if (stashterm(&term)) {
    perror("saveterm");
    exit(ERR);
  }
  if (termsize(term)) {
    perror("termsize");
    retv = ERR;
    goto end;
  }

  char *line = (char *)malloc(sizeof(char) * (term->cols + 1));
  memset(line, 'X', term->cols);
  line[term->cols] = '\0';

  for (int i=0; i < term->rows; i++) {
    printf("%s", line);
  }
  printf("\n");
  sleep(3);

end:
  resetterm(term);
  return 0;
}
