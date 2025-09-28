#ifndef CURSETREE_TERMIO_H
#define CURSETREE_TERMIO_H

#include "term.h"

enum crs_termmode {
  /* tty cbreak mode */
  TMODE_CBREAK,
  /* tty canonical mode */
  TMODE_CANON,
  /* tty raw mode */
  TMODE_RAW,
  /* tty cooked mode (ISIG & IXON not modified)*/
  TMODE_NOCBREAK,
  /* tty cooked mode (ISIG & IXON set) */
  TMODE_NORAW,
};

int termmode_raw(struct ct_term *const term);

#endif /* CURSETREE_TERMIO_H */
