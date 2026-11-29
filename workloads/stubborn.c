/*
 * stubborn - test workload that ignores SIGTERM, to demonstrate the SIGKILL fallback.
 * Owner: M1. Issue #3.
 *
 * PLACEHOLDER so the build works. Replace with a deterministic workload:
 * fixed duration, fixed exit code, a line of output at start and end.
 */
#include <stdio.h>

int main(void)
{
    printf("stubborn: placeholder, not implemented yet (M1, issue #3)\n");
    return 0;
}
