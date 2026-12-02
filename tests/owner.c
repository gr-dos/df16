/*
 * DOS test of dos_drive_owner (src/drives.c), run by tests/run.sh under
 * DOSBox-X.  Prints, for each drive named by a letter in the argument,
 * a line with the letter and its owner: the owning letter, or "-" for
 * none or unknown.  "OWNER AB" might print "A=A" and "B=A".
 */

#include <stdio.h>
#include "drives.h"

int main(int argc, char **argv)
{
    const char *p;
    char pair[5];
    int c, owner;

    pair[1] = '=';
    pair[3] = '\n';
    pair[4] = '\0';
    for (p = argc > 1 ? argv[1] : ""; *p != '\0'; p++) {
        c = *p & ~0x20;             /* upper case */
        if (c < 'A' || c > 'Z')
            continue;
        owner = dos_drive_owner(c - 'A');
        pair[0] = (char)c;
        pair[2] = (char)(owner < 0 ? '-' : 'A' + owner);
        fputs(pair, stdout);
    }
    return 0;
}
