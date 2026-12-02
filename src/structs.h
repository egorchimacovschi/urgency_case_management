/*
 * structs.h - Data structures: units, incidents, interventions, queues and the stack
 */

#ifndef STRUCTS_H
#define STRUCTS_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Unit {
    int id;
    char type;
    int availability;
};

struct Incident {
    int id;
    char priority[7];
    char *description;
    char status[11];
};

struct Intervention {
    struct Incident *incident;
    struct Unit *unit;
};

typedef struct IncidentNode {
    struct Incident incident;
    struct IncidentNode *next;
    struct IncidentNode *prev;
} IncidentNode, *IncidentList;

typedef struct InterventionNode {
    struct Intervention intervention;
    struct InterventionNode *next;
    struct InterventionNode *prev;
} InterventionNode, *InterventionList;

typedef struct QueueNode {
    IncidentNode *data;
    struct QueueNode *next;
} QueueNode;

typedef struct Queue_Incident {
    QueueNode *front, *rear;
} Queue_Incident;

typedef struct UnitQueueNode {
    struct Unit *unit;
    struct UnitQueueNode *next;
} UnitQueueNode;

typedef struct Queue_Unit {
    UnitQueueNode *front, *rear;
    int length;
} Queue_Unit;

typedef struct StackNode {
    InterventionNode *data;
    struct StackNode *next;
} StackNode;

typedef struct Stack_Intervention {
    StackNode *top;
} Stack_Intervention;

struct system {
    struct Unit *units;
    int num_Units;

    IncidentList incidents;
    InterventionList interventions;

    Queue_Incident *queues;
    Queue_Unit *unit_queue;

    Stack_Intervention *stack_intervention;
};

#endif
