/*
 * main.c - Entry point of the urgency case management system
 *
 * Usage: urgency_cases <input_file> [output_file]
 * Results go to stdout when no output file is given.
 */

#include "commands.h"
#include "queue.h"
#include "stack.h"
#include "system.h"

int main(int argc, char *argv[])
{
    struct system *System = NULL;
    FILE *file_in = NULL, *file_out = stdout;

    if (argc < 2 || argc > 3) {
        fprintf(stderr, "Usage: %s <input_file> [output_file]\n", argv[0]);
        return 1;
    }

    file_in = fopen(argv[1], "r");
    if (!file_in) {
        perror(argv[1]);
        return 1;
    }

    if (argc == 3) {
        file_out = fopen(argv[2], "w");
        if (!file_out) {
            perror(argv[2]);
            fclose(file_in);
            return 1;
        }
    }

    init_system(&System);
    read_units(System, file_in);

    init_unit_queue(System);
    enqueue_units(System);

    init_queues(System);
    init_incidents(System);
    init_stack(System);
    init_interventions(System);

    do_instrs(System, file_in, file_out);

    free_all(System);

    fclose(file_in);
    if (file_out != stdout)
        fclose(file_out);
    return 0;
}
