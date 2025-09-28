#ifndef CURSETREE_PGETPPID_H
#define CURSETREE_PGETPPID_H

#include <sys/types.h>

/* XXX: WARNING: TODO: Linux kernel specific
 * TASK_COMM_LEN isn't accessible in userspace so we define CT_PROC_NAME_MAX
 * instead, representing the maximum (in most instances) truncated length of
 * a process' Name field in /proc/pid/status.
 */
#define CT_PROC_NAME_MAX 16

int pgetppid(const pid_t pid, pid_t *const ppid, char *const name);

#endif
