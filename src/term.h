#ifndef _CURSETREE_TERM_H
#define _CURSETREE_TERM_H

#include <termios.h>
#include <sys/ioctl.h>

#include "ct_shared.h"

struct ct_term {
  const int fd;
  pos cols;
  pos rows;

  struct termios termios;
  const struct termios termios0;
};

static inline int ct_termsize(struct ct_term *const term) {
  struct winsize argp;
  if (ioctl(term->fd, TIOCGWINSZ, &argp) == -1)
    return ERR;

  term->rows = argp.ws_row;
  term->cols = argp.ws_col;
  return OK;
}

int ct_stashterm(struct ct_term **const term);
int ct_applyterm(struct ct_term *const term);
void ct_resetterm(struct ct_term *const term);

#endif /* _CURSETREE_TERM_H */
