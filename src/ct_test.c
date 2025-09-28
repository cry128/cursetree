#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "term.h"
#include "termio.h"

int main(void) {
  struct ct_term *term;
  int retv = OK;
  
  if (ct_stashterm(&term)) {
    perror("saveterm");
    exit(ERR);
  }
  if (ct_termsize(term)) {
    perror("termsize");
    retv = ERR;
    goto end;
  }

  if (termmode_raw(term)) {
    perror("termmode_raw");
    retv = ERR;
    goto end;
  }
  
  printf("%d - %d (%d)\n", term->rows, term->cols, term->fd);
  
  // char *line = (char *)malloc(sizeof(char) * (term->cols + 1));
  // memset(line, 'X', term->cols);
  // line[term->cols] = '\0';

  // for (int i=0; i < term->rows; i++) {
  //   printf("%s", line);
  // }
  // printf("\n");
  while (1)
    sleep(3);

end:
  ct_resetterm(term);
  return retv;
}
