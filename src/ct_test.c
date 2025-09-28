#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#include "ansi.h"
#include "term.h"
#include "termio.h"
#include "pgetppid.h"

int main(void) {
  struct ct_term *term;
  int retv = OK;

  if (ct_stashterm(&term)) {
    perror("saveterm");
    return ERR;
  }
  if (ct_termsize(term)) {
    perror("termsize");
    goto fail;
  }

  if (termmode_raw(term)) {
    perror("termmode_raw");
    goto fail;
  }
  printf(ANSI_ALTBUF ANSI_HOME);

  pid_t pid = getpid();
  pid_t ppid;
  char name[CT_PROC_NAME_MAX];
  while (pgetppid(pid, &ppid, name) != -1) {
    printf("%s (%d)\r\n", name, ppid);
    pid = ppid;
  }

  int i;
  for (i = 0; i < 10; i++) {
    printf( "%d" ANSI_CMR "\n", i);
    sleep(1);
  }
  for (; i-- >= 0;) {
    printf("%d" ANSI_CMLN(2) "\n", i);
    sleep(1);
  }
  

end:
  printf(ANSI_REGBUF);
  ct_resetterm(term);
  return retv;

fail:
  retv = ERR;
  goto end;
}
