/*
 * report - simulated report: short run that ends on its own, with a fixed exit code.
 * Owner: M1. Issue #3.
 */

#include <stdio.h>
#include <unistd.h>

int main(void)
{
	puts("report: started");
	fflush(stdout);

	sleep(3);

	puts("report: finished");
	return 3;
}
