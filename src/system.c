/*
 * system.c - System initialisation and cleanup
 */

#include "system.h"
#include "queue.h"
#include "stack.h"

void init_system(struct system **System)
{
    *System = malloc(sizeof(struct system));
    if (!*System) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    (*System)->num_Units = 0;
    (*System)->units = NULL;
    (*System)->incidents = NULL;
    (*System)->interventions = NULL;
    (*System)->queues = NULL;
    (*System)->unit_queue = NULL;
    (*System)->stack_intervention = NULL;
}

/* Response units are stored as an array of structs. */
void read_units(struct system *System, FILE *file_in)
{
    int num = 0, i = 0, id = 0;
    char type = '0';

    fscanf(file_in, "%d", &num);

    System->units = malloc(num * sizeof(struct Unit));
    if (!System->units) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    System->num_Units = num;

    for (i = 0; i < num; i++) {
        fscanf(file_in, "%d %c", &id, &type);

        (System->units)[i].id = id;
        (System->units)[i].type = type;
        (System->units)[i].availability = 1;
    }
}

/*
 * The incident list is a circular doubly linked list with a sentinel node.
 * A dummy placeholder incident plays the role of the sentinel.
 */
void init_incidents(struct system *System)
{
    IncidentList sentinel = NULL;

    System->incidents = malloc(sizeof(IncidentNode));
    if (!System->incidents) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    sentinel = System->incidents;
    sentinel->next = sentinel;
    sentinel->prev = sentinel;

    sentinel->incident.id = 0;
    strcpy(sentinel->incident.priority, "low");
    strcpy(sentinel->incident.status, "solved");

    sentinel->incident.description = malloc(strlen("test incident") + 1);
    if (!sentinel->incident.description) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }
    strcpy(sentinel->incident.description, "test incident");
}

/*
 * Interventions are kept in a circular doubly linked list with a sentinel
 * node.
 */
void init_interventions(struct system *System)
{
    InterventionList sentinel = NULL;

    System->interventions = malloc(sizeof(InterventionNode));
    if (!System->interventions) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    sentinel = System->interventions;
    sentinel->next = sentinel;
    sentinel->prev = sentinel;
}

static void free_incidents(IncidentList incidents)
{
    if (!incidents)
        return;

    IncidentNode *curr = NULL, *temp = NULL;

    curr = incidents->next;

    while (curr != incidents) {
        temp = curr;
        curr = curr->next;

        free(temp->incident.description);
        free(temp);
    }

    free(incidents->incident.description);
    free(incidents);
}

static void free_interventions(InterventionList intervention_list)
{
    if (!intervention_list)
        return;

    InterventionNode *curr = NULL, *temp = NULL;

    curr = intervention_list->next;

    while (curr != intervention_list) {
        temp = curr;
        curr = curr->next;

        free(temp);
    }
    free(intervention_list);
}

void free_all(struct system *System)
{
    if (!System)
        return;

    if (System->units)
        free(System->units);

    if (System->incidents)
        free_incidents(System->incidents);

    if (System->interventions)
        free_interventions(System->interventions);

    if (System->queues)
        free_queues(System->queues);

    if (System->unit_queue)
        free_unit_queue(System->unit_queue);

    if (System->stack_intervention)
        free_stack(System->stack_intervention);

    free(System);
}
