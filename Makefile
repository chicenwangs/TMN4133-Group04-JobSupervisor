# JobSupervisor - TMN4133 Group 04
# Build everything:   make
# Remove binaries:    make clean
# Try one module:     put a test main() in scratch/try_x.c, then: make scratch/try_x
#
# Equivalent to:
#   gcc -Wall -Wextra -g -o jobsupervisor src/*.c
#   gcc -Wall -Wextra -g -o workloads/backup workloads/backup.c   (same for report, stubborn)

CC        = gcc
CFLAGS    = -Wall -Wextra -g
SRC       = src/main.c src/jobs.c src/events.c src/control.c src/log.c src/ui.c
MODULES   = $(filter-out src/main.c,$(SRC))
WORKLOADS = workloads/backup workloads/report workloads/stubborn

all: jobsupervisor $(WORKLOADS)

jobsupervisor: $(SRC) src/jobs.h
	$(CC) $(CFLAGS) -o $@ $(SRC)

workloads/%: workloads/%.c
	$(CC) $(CFLAGS) -o $@ $<

# scratch/ holds personal test programs (ignored by git). Each has its own
# main() and is linked with every module except src/main.c.
scratch/%: scratch/%.c $(MODULES) src/jobs.h
	$(CC) $(CFLAGS) -Isrc -o $@ $< $(MODULES)

clean:
	rm -f jobsupervisor $(WORKLOADS)

.PHONY: all clean
