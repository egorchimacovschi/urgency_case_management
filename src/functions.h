/*
 * functions.h - Function declarations for the dispatch system
 */

#ifndef FUNCTIONS_H
#define FUNCTIONS_H

#include "lists_queues.h"

void init_system(struct system **System);
void read_units(struct system *System, FILE *file_in);

void init_unit_queue(struct system *System);
void enqueue_units(struct system *System);

void init_queues(struct system *System);
void init_incidents(struct system *System);
void init_stack(struct system *System);
void init_interventions(struct system *System);

int check_for_instruction(char *buffer);
void do_instrs(struct system *System, FILE *file_in, FILE *file_out);

void push(struct system *System, InterventionNode *interventionNode);
InterventionNode *pop(struct system *System);

int get_priority(char *description);
IncidentNode *find_incident_node(struct system *System, \
    struct Incident *incident);

void enqueue_incident_rear(struct system *System, IncidentNode *new_incident);
void enqueue_incident_front(struct system *System, IncidentNode *new_incident);

QueueNode *dequeue_incident(Queue_Incident *queue);
UnitQueueNode *dequeue_unit(Queue_Unit *unit_queue);

void add_incident(struct system *System, FILE *file_in);
void add_intervention(struct system *System, QueueNode *temp_incident, \
    UnitQueueNode *temp_unit);
void remove_intervention(struct system *System, InterventionNode *node);

void check_available_units(struct system *System, FILE *file_out);

void dispatch(struct system *System, FILE *file_out);
void undo_last_dispatch(struct system *System, FILE *file_out);
void solved_incident(struct system *System, FILE *file_in, FILE *file_out);

void show_unit(struct system *System, FILE *file_in, FILE *file_out);
void show_incident(struct system *System, FILE *file_in, FILE *file_out);
void show_interventions(struct system *System, FILE *file_out);

void free_incidents(IncidentList incident_list);
void free_interventions(InterventionList intervention_list);
void free_queues(Queue_Incident *queues);
void free_unit_queue(Queue_Unit *unit_queue);
void free_all(struct system *System);

#endif
