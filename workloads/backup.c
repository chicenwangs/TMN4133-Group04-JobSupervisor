/*
 * backup - simulated backup: runs long enough to pause and resume, then exits 0.
 * Owner: M1. Issue #3.
 */

#include <stdio.h>
#include <unistd.h>

int main(void)
{
	puts("backup: started");
	fflush(stdout);

	for (int i = 0; i < 10; i++) {
		sleep(1);
	}

	puts("backup: finished");
	return 0;
}
