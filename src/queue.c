/*
 * queue.c - Priority queues and availability queue
 */

#include "queue.h"

void init_unit_queue(struct system *System)
{
    System->unit_queue = malloc(sizeof(Queue_Unit));
    if (!System->unit_queue) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    System->unit_queue->length = 0;
    System->unit_queue->front = NULL;
    System->unit_queue->rear = NULL;
}

/* Puts every unit into the availability queue, in input order. */
void enqueue_units(struct system *System)
{
    UnitQueueNode *new_queue_unit_node = NULL;
    int i = 0;

    if (!System->unit_queue)
        init_unit_queue(System);

    for (i = 0; i < System->num_Units; i++) {
        new_queue_unit_node = NULL;

        new_queue_unit_node = malloc(sizeof(UnitQueueNode));
        if (!new_queue_unit_node) {
            fprintf(stderr, "Memory allocation fail\n");
            exit(1);
        }

        new_queue_unit_node->unit = &(System->units)[i];
        new_queue_unit_node->next = NULL;

        if (!System->unit_queue->rear) {
            System->unit_queue->rear = new_queue_unit_node;
            System->unit_queue->front = new_queue_unit_node;
        } else {
            System->unit_queue->rear->next = new_queue_unit_node;
            System->unit_queue->rear = new_queue_unit_node;
        }

        System->unit_queue->length++;
    }
}

void init_queues(struct system *System)
{
    int i = 0;

    System->queues = malloc(3 * sizeof(Queue_Incident));
    if (!System->queues) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    for (i = 0; i < 3; i++) {
        (System->queues)[i].front = NULL;
        (System->queues)[i].rear = NULL;
    }
}

int get_priority(char *priority)
{
    if (strcmp(priority, "low") == 0)
        return 0;
    else if (strcmp(priority, "medium") == 0)
        return 1;
    else
        return 2;
}

/*
 * Finds and returns the node of the circular list that holds the given
 * incident (matched by ID).
 */
IncidentNode *find_incident_node(struct system *System, struct Incident *incident)
{
    if (!System || !System->incidents || !incident)
        return NULL;

    IncidentNode *curr = NULL;

    curr = System->incidents->next;

    while (curr != System->incidents) {
        if (curr->incident.id == incident->id)
            return curr;

        curr = curr->next;
    }

    return NULL;
}

void enqueue_incident_rear(struct system *System, IncidentNode *new_incident)
{
    QueueNode *new_queue_node = NULL;
    int priority = 0;

    priority = get_priority(new_incident->incident.priority);

    new_queue_node = malloc(sizeof(QueueNode));
    if (!new_queue_node) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    new_queue_node->data = new_incident;
    new_queue_node->next = NULL;

    if (!(System->queues)[priority].rear) {
        (System->queues)[priority].rear = new_queue_node;
        (System->queues)[priority].front = new_queue_node;
    } else {
        (System->queues)[priority].rear->next = new_queue_node;
        (System->queues)[priority].rear = new_queue_node;
    }
}

void enqueue_incident_front(struct system *System, IncidentNode *new_incident)
{
    if (!System || !System->queues)
        return;

    QueueNode *new_node = NULL;
    int priority = 0;

    priority = get_priority(new_incident->incident.priority);

    new_node = malloc(sizeof(QueueNode));
    if (!new_node) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    new_node->data = new_incident;
    new_node->next = System->queues[priority].front;

    System->queues[priority].front = new_node;

    if (System->queues[priority].rear == NULL)
        System->queues[priority].rear = new_node;
}

QueueNode *dequeue_incident(Queue_Incident *queue)
{
    QueueNode *temp = NULL;

    temp = queue->front;

    if (!temp)
        return NULL;

    queue->front = queue->front->next;
    if (!queue->front)
        queue->rear = NULL;

    return temp;
}

UnitQueueNode *dequeue_unit(Queue_Unit *unit_queue)
{
    UnitQueueNode *temp = NULL;

    temp = unit_queue->front;

    if (!temp)
        return NULL;

    unit_queue->front = unit_queue->front->next;
    if (!unit_queue->front)
        unit_queue->rear = NULL;
    unit_queue->length--;

    return temp;
}

void free_queues(Queue_Incident *queues)
{
    int i = 0;

    if (!queues)
        return;

    QueueNode *curr = NULL, *temp = NULL;

    for (i = 0; i < 3; i++) {
        curr = queues[i].front;

        while (curr) {
            temp = curr;
            curr = curr->next;
            free(temp);
        }
    }

    free(queues);
}

void free_unit_queue(Queue_Unit *unit_queue)
{
    if (!unit_queue)
        return;

    UnitQueueNode *curr = NULL, *temp = NULL;

    curr = unit_queue->front;

    while (curr) {
        temp = curr;
        curr = curr->next;
        free(temp);
    }

    free(unit_queue);
}
