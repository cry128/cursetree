#include <fcntl.h>
#include <sys/ioctl.h>
#include <stdlib.h>
#include <unistd.h>

#include "term.h"

int getterm(struct ct_term *const term) {
  if ((term->fd = open("/dev/tty", O_RDONLY)) == -1)
    return 1;
  if (tcgetattr(term->fd, &term->termios0) == -1)
    return 1;
  term->termios = term->termios0;
  return 0;
}

void endterm(struct ct_term *const term) {
  if (term->fd != -1) {
    close(term->fd);
    /* WARNING: should tcsetattr instead be called on term->fd before closing? */
    tcsetattr(STDIN_FILENO, TCSANOW, &term->termios0);
  }
  free(term);
}

int termsize(struct ct_term *const term) {
  struct winsize argp;
  if (ioctl(term->fd, TIOCGWINSZ, &argp) == -1)
    return 1;

  term->rows = argp.ws_row;
  term->cols = argp.ws_col;
  return 0;
}
