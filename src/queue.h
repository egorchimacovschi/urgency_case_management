/*
 * queue.h - Priority queues and availability queue
 */

#ifndef QUEUE_H
#define QUEUE_H

#include "structs.h"

void init_unit_queue(struct system *System);
void enqueue_units(struct system *System);
void init_queues(struct system *System);
int get_priority(char *priority);
IncidentNode *find_incident_node(struct system *System, struct Incident *incident);
void enqueue_incident_rear(struct system *System, IncidentNode *new_incident);
void enqueue_incident_front(struct system *System, IncidentNode *new_incident);
QueueNode *dequeue_incident(Queue_Incident *queue);
UnitQueueNode *dequeue_unit(Queue_Unit *unit_queue);
void free_queues(Queue_Incident *queues);
void free_unit_queue(Queue_Unit *unit_queue);

#endif
