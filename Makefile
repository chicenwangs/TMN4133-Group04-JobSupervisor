# JobSupervisor - TMN4133 Group 04
# Build everything:   make
# Remove binaries:    make clean
#
# Equivalent to:
#   gcc -Wall -Wextra -g -o jobsupervisor src/*.c
#   gcc -Wall -Wextra -g -o workloads/backup workloads/backup.c   (same for report, stubborn)

CC        = gcc
CFLAGS    = -Wall -Wextra -g
SRC       = src/main.c src/jobs.c src/events.c src/control.c src/log.c src/ui.c
WORKLOADS = workloads/backup workloads/report workloads/stubborn

all: jobsupervisor $(WORKLOADS)

jobsupervisor: $(SRC) src/jobs.h
	$(CC) $(CFLAGS) -o $@ $(SRC)

workloads/%: workloads/%.c
	$(CC) $(CFLAGS) -o $@ $<

clean:
	rm -f jobsupervisor $(WORKLOADS)

.PHONY: all clean
