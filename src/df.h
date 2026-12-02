#ifndef DF_H
#define DF_H

#include <stdio.h>
#include "format.h"
#include "options.h"

/* exit statuses, also used as "worst so far" */
#define RC_OK     0
#define RC_FAIL   1     /* a requested drive failed, or no drives found */
#define RC_FATAL  2     /* usage error or output write error */

/*
 * The drive-query boundary.  main.c supplies the DOS calls; the host
 * tests supply mocks.  Drives are 0 for A:, 1 for B:, ...
 */
struct df_ops {
    int (*current_drive)(void);
    /* DOS's logical-drive count: an upper bound, not all present */
    int (*drive_count)(void);
    /* The drive whose letter is active for this drive's device, if the
     * device has several letters; -1 if it has one or that is unknown.
     * Must not access the disk. */
    int (*drive_owner)(int drive);
    /* 0 on success, nonzero if the drive is invalid or not ready */
    int (*query)(int drive, struct diskfree *df);
};

/*
 * Report the drives named by the non-NULL argv[1..argc-1] (as left by
 * parse_options), or scan the drive range if there are none.  The scan
 * leaves out A: or B: when it is an inactive second letter for a drive
 * (see drive_owner); a named drive is always queried.  Rows go
 * to out and diagnostics to err.  Returns the exit status.
 */
int df_run(const struct options *o, int argc, char **argv,
           const struct df_ops *ops, FILE *out, FILE *err);

#endif
