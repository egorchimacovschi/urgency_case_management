/*
 * commands.h - Command dispatch and handlers
 */

#ifndef COMMANDS_H
#define COMMANDS_H

#include "structs.h"

int check_for_instruction(char *buffer);
void do_instrs(struct system *System, FILE *file_in, FILE *file_out);

void add_incident(struct system *System, FILE *file_in);
void dispatch(struct system *System, FILE *file_out);
void undo_last_dispatch(struct system *System, FILE *file_out);
void solved_incident(struct system *System, FILE *file_in, FILE *file_out);
void check_available_units(struct system *System, FILE *file_out);
void show_unit(struct system *System, FILE *file_in, FILE *file_out);
void show_incident(struct system *System, FILE *file_in, FILE *file_out);
void show_interventions(struct system *System, FILE *file_out);

#endif
