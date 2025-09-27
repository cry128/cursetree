#include <fcntl.h>
#include <stdlib.h>
#include <unistd.h>

#include "ct_alloc.h"
#include "term.h"

static inline int ct_tty(struct termios *restrict const termios) {
  int fd = open("/dev/tty", O_RDONLY);

  if (fd != -1 && tcgetattr(fd, termios) == -1) {
    close(fd);
    return -2;
  }
end:
  return fd;
}

int ct_stashterm(struct ct_term **restrict term) {
  struct ct_term *t = (struct ct_term *)malloc(sizeof(struct ct_term));
  
  // cast away the const to initialise these fields
  *(int *)&(*term)->fd = ct_tty((struct termios *)&(*term)->termios0);

  if ((*term)->fd < 0) {
    free(*term);
    return NERR;
  }
  // duplicate as termios0 will now be readonly
  (*term)->termios = (*term)->termios0;
  ct_termsize(*term);

  return OK;
}

void ct_resetterm(struct ct_term *const term) {
  if (term->fd != -1) {
    close(term->fd);
    /* WARNING: should tcsetattr instead be called on term->fd before closing?
     */
    tcsetattr(STDIN_FILENO, TCSANOW, &term->termios0);
  }
  free(term);
}

