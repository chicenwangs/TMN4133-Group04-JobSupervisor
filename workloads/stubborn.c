/*
 * stubborn - test workload that ignores SIGTERM, to demonstrate the SIGKILL fallback.
 * Owner: M1. Issue #3.
 */

#include <signal.h>
#include <stdio.h>
#include <unistd.h>

int main(void)
{
	/* Ignore SIGTERM so the supervisor cna test its SIGKILL fallbacl */
	if (signal(SIGTERM, SIG_IGN) == SIG_ERR) {
		perror("signal");
		return -1;
	}

	puts("stubborn: started");
	fflush(stdout);

	sleep(30);

	puts("stubborn: finished");
	return 0;
}
