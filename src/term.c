#include <fcntl.h>
#include <string.h>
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

static inline void ct_resettermios(struct ct_term *restrict const term) {
  term->termios = term->termios0;
}

int ct_applyterm(struct ct_term *restrict const term) {
  return tcsetattr(term->fd, TCSANOW, &term->termios);
}

int ct_stashterm(struct ct_term **restrict term) {
  // struct ct_term *t = (struct ct_term *)malloc(sizeof(struct ct_term));
  *term = (struct ct_term *)malloc(sizeof(struct ct_term));
  memset(*term, 0, sizeof(struct ct_term));
  
  // cast away the const to initialise these fields
  *(int *)&(*term)->fd = ct_tty((struct termios*)&(*term)->termios0);

  if ((*term)->fd < 0) {
    free(*term);
    return NERR;
  }
  // duplicate as termios0 will now be readonly
  ct_resettermios(*term);
  return ct_termsize(*term);
}

void ct_resetterm(struct ct_term *const term) {
  if (term->fd != -1) {
    ct_resettermios(term);
    ct_applyterm(term);
    close(term->fd);
  }
  free(term);
}

/* TODO: use pgetppid() and write a terminfo parser, otherwise default to TERM */
// static inline int ct_detectterm() {
//   secure_getenv("TERM");
// }
