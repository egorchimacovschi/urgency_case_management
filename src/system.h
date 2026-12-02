/*
 * system.h - System initialisation and cleanup
 */

#ifndef SYSTEM_H
#define SYSTEM_H

#include "structs.h"

void init_system(struct system **System);
void read_units(struct system *System, FILE *file_in);
void init_incidents(struct system *System);
void init_interventions(struct system *System);
void free_all(struct system *System);

#endif
