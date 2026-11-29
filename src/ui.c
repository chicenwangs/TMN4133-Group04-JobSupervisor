/*
 * ui.c - interactive menu, --script mode, and the SIGINT (Ctrl+C) handler.
 * Owner: M4. Issues #8, #9 and #11.
 *
 * STUB: these placeholders only keep the build working.
 */
#include <stdio.h>
#include "jobs.h"

int sigint_init(void)
{
    return 0;
}

int sigint_pending(void)
{
    return 0;
}

int run_menu(void)
{
    printf("[stub] menu not implemented yet (M4, issue #8)\n");
    return 0;
}

int run_script(const char *path)
{
    printf("[stub] script mode not implemented yet (M4, issue #9): %s\n", path);
    return 0;
}
