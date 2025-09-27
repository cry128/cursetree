#ifndef CURSETREE_SHARED_H
#define CURSETREE_SHARED_H

/* Standard success/failure status codes.
 * NERR is used when positive integers are reserved
 * for non-error value return codes on success.
 */
#define OK (0)
#define ERR (1)
#define NERR (-1)

/* Initial row and column coordinates. */
#define ROW0 1
#define COL0 1

typedef unsigned short pos;
typedef unsigned char glyph;

#endif /* CURSETREE_SHARED_H */
