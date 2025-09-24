#include <fcntl.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#include "_ct_shared.h"
#include "term.h"

int stashterm(const struct ct_term **const term) {
  struct ct_term *t = (struct ct_term *)malloc(sizeof(struct ct_term));

  t->fd = open("/dev/tty", O_RDONLY);
  if (t->fd == -1)
    goto fail;
  else if (tcgetattr(t->fd, &t->termios0) == -1) {
    close(t->fd);
    goto fail;
  }
  t->termios = t->termios0;

  *term = t;
  return OK;

fail:
  free(t);
  return ERR;
}

void resetterm(struct ct_term *const term) {
  if (term->fd != -1) {
    close(term->fd);
    /* WARNING: should tcsetattr instead be called on term->fd before closing?
     */
    tcsetattr(STDIN_FILENO, TCSANOW, &term->termios0);
  }
  free(term);
}

int termsize(struct ct_term *const term) {
  struct winsize argp;
  if (ioctl(term->fd, TIOCGWINSZ, &argp) == -1)
    return ERR;

  term->rows = argp.ws_row;
  term->cols = argp.ws_col;
  return OK;
}
