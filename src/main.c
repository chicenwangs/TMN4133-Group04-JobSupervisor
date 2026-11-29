/*
 * main.c - program entry: pick the mode, set up signals, run, shut down.
 * Owner: M4.
 *
 *   ./jobsupervisor                     interactive menu
 *   ./jobsupervisor --script demo.jobs  run commands from a file
 */
#include <stdio.h>
#include <string.h>
#include "jobs.h"

int main(int argc, char *argv[])
{
    const char *script = NULL;

    if (argc == 3 && strcmp(argv[1], "--script") == 0) {
        script = argv[2];
    } else if (argc != 1) {
        fprintf(stderr, "usage: %s [--script FILE]\n", argv[0]);
        return 2;
    }

    log_set_mode(script ? "CLI" : "MENU");

    if (events_init() != 0 || sigint_init() != 0) {
        fprintf(stderr, "jobsupervisor: could not set up signal handling\n");
        return 1;
    }

    int status = script ? run_script(script) : run_menu();

    shutdown_all();   /* menu exit, end of script, EOF and Ctrl+C all end here */
    return status;
}
