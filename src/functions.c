/*
 * functions.c - Dispatch logic: initialisation, queues, stack and command handlers
 */

#include "functions.h"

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

    if (!System->unit_queue) init_unit_queue(System);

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

        System->unit_queue->length ++;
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

void init_stack(struct system *System)
{
    System->stack_intervention = malloc(sizeof(Stack_Intervention));
    if (!System->stack_intervention) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    System->stack_intervention->top = NULL;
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

/* Maps a command name to a number from 1 to 8. */
int check_for_instruction(char *buffer)
{
    if (strcmp(buffer, "ADD_INCIDENT") == 0) {
        return 1;
    } else if (strcmp(buffer, "CHECK_UNITS_AVAILABILITY") == 0) {
        return 2;
    } else if (strcmp(buffer, "DISPATCH") == 0) {
        return 3;
    } else if (strcmp(buffer, "UNDO_LAST_DISPATCH") == 0) {
        return 4;
    } else if (strcmp(buffer, "SOLVED_INCIDENT") == 0) {
        return 5;
    } else if (strcmp(buffer, "SHOW_UNIT") == 0) {
        return 6;
    } else if (strcmp(buffer, "SHOW_INCIDENT") == 0) {
        return 7;
    } else if (strcmp(buffer, "SHOW_INTERVENTIONS") == 0) {
        return 8;
    } else {
        return 0;
    }
}

/* Reads a command and runs the function mapped to it. */
void do_instrs(struct system *System, FILE *file_in, FILE *file_out)
{
    int num_instrs = 0, i = 0, type_of_instrs = 0;
    char buffer[100];

    fscanf(file_in, "%d", &num_instrs);
    for (i = 0; i < num_instrs; i++) {
        fscanf(file_in, "%s", buffer);
        type_of_instrs = check_for_instruction(buffer);

        switch (type_of_instrs) {
            case 1:
                add_incident(System, file_in);
                break;
            case 2:
                check_available_units(System, file_out);
                break;
            case 3:
                dispatch(System, file_out);
                break;
            case 4:
                undo_last_dispatch(System, file_out);
                break;
            case 5:
                solved_incident(System, file_in, file_out);
                break;
            case 6:
                show_unit(System, file_in, file_out);
                break;
            case 7:
                show_incident(System, file_in, file_out);
                break;
            case 8:
                show_interventions(System, file_out);
                break;
            default:
                break;
        }
    }
}

void push(struct system *System, InterventionNode *interventionNode)
{
    StackNode *new_stack_node = malloc(sizeof(StackNode));

    if (!System->stack_intervention) {
        init_stack(System);
    }

    if (!new_stack_node) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    new_stack_node->data = interventionNode;
    new_stack_node->next = System->stack_intervention->top;
    System->stack_intervention->top = new_stack_node;
}

InterventionNode *pop(struct system *System)
{
    if (!System->stack_intervention || !System->stack_intervention->top)
        return NULL;

    StackNode *temp_stack_node = System->stack_intervention->top;
    InterventionNode *temp = temp_stack_node->data;

    System->stack_intervention->top = temp_stack_node->next;
    free(temp_stack_node);

    return temp;
}

int get_priority(char *priority)
{
    if (strcmp(priority, "low") == 0) return 0;
    else if (strcmp(priority, "medium") == 0) return 1;
    else return 2;
}

/*
 * Finds and returns the node of the circular list that holds the given
 * incident (matched by ID).
 */
IncidentNode *find_incident_node(struct system *System, \
    struct Incident *incident)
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
    if (!System || !System->queues) return;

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

    if (!temp) return NULL;

    queue->front = queue->front->next;
    if (!queue->front) queue->rear = NULL;

    return temp;
}

UnitQueueNode *dequeue_unit(Queue_Unit *unit_queue)
{
    UnitQueueNode *temp = NULL;

    temp = unit_queue->front;

    if (!temp) return NULL;

    unit_queue->front = unit_queue->front->next;
    if (!unit_queue->front) unit_queue->rear = NULL;
    unit_queue->length --;

    return temp;
}

/*
 * Appends a new incident to the end of the list and enqueues it in the
 * waiting queue that matches its priority.
 */
void add_incident(struct system *System, FILE *file_in)
{

    IncidentList sentinel = NULL;
    IncidentNode *new_incident = NULL;
    int id  = 0;
    char buffer[100];

    sentinel = System->incidents;

    new_incident = malloc(sizeof(IncidentNode));
    if (!new_incident) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    new_incident->next = NULL;
    new_incident->prev = NULL;

    fscanf(file_in, "%d", &id);
    new_incident->incident.id = id;

    fscanf(file_in, "%s", buffer);
    strcpy(new_incident->incident.priority, buffer);

    strcpy(new_incident->incident.status, "queued");

    fgetc(file_in);
    fgetc(file_in);
    fgets(buffer, 100, file_in);
    buffer[strlen(buffer) - 2] = '\0';

    new_incident->incident.description = malloc(strlen(buffer) + 1);
    if (!new_incident->incident.description) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }
    strcpy(new_incident->incident.description, buffer);

    new_incident->next = sentinel;
    new_incident->prev = sentinel->prev;
    sentinel->prev = new_incident;
    new_incident->prev->next = new_incident;

    enqueue_incident_rear(System, new_incident);
}

void remove_intervention(struct system *System, InterventionNode *node)
{
    if (!System->interventions) return;

    InterventionNode *copy = NULL;

    copy = System->interventions->next;

    while (copy != System->interventions) {
        if (copy->intervention.incident->id == node->intervention.incident->id)
            break;

        copy = copy->next;
    }

    if (copy == System->interventions)
        return;

    copy->next->prev = copy->prev;
    copy->prev->next = copy->next;

    copy->next = NULL;
    copy->prev = NULL;
}


/*
 * Prints the number of response units available right now (the length of
 * the availability queue).
 */
void check_available_units(struct system *System, FILE *file_out)
{
    int num = 0;

    if (!System->unit_queue) num = 0;
    else num = System->unit_queue->length;

    fprintf(file_out, "Number of available units: %d\n", num);
}

void add_intervention(struct system *System, QueueNode *temp_incident,\
     UnitQueueNode *temp_unit)
{
    InterventionList sentinel = NULL;
    InterventionNode *new_node = NULL;

    if (!System->interventions) {
        init_interventions(System);
    }

    sentinel = System->interventions;

    new_node = malloc(sizeof(InterventionNode));
    if (!new_node) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    strcpy(temp_incident->data->incident.status, "intervened");
    temp_unit->unit->availability = 0;

    new_node->intervention.incident = &temp_incident->data->incident;
    new_node->intervention.unit = temp_unit->unit;

    new_node->next = sentinel;
    new_node->prev = sentinel->prev;
    sentinel->prev = new_node;
    new_node->prev->next = new_node;
}

/*
 * Takes the first incident from the highest-priority non-empty queue and
 * the first available unit, starts an intervention and pushes it onto the
 * stack.
 */
void dispatch(struct system *System, FILE *file_out)
{
    QueueNode *temp_incident = NULL;
    UnitQueueNode *temp_unit = NULL;

    if (!System->unit_queue->length || !((System->queues)[2].rear || \
    (System->queues)[1].rear || (System->queues)[0].rear)) {
        fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }

    if ((System->queues)[2].front) {
        temp_incident = dequeue_incident(&(System->queues)[2]);
    } else if ((System->queues)[1].front) {
        temp_incident = dequeue_incident(&(System->queues)[1]);
    } else {
        temp_incident = dequeue_incident(&(System->queues)[0]);
    }

    temp_unit = dequeue_unit(System->unit_queue);
    add_intervention(System, temp_incident, temp_unit);
    push(System, System->interventions->prev);

    free(temp_incident);
    free(temp_unit);
}

/*
 * Cancels the most recent unfinished intervention on the stack: the
 * incident goes back to the front of its queue and the unit to the
 * availability queue.
 */
void undo_last_dispatch(struct system *System, FILE *file_out)
{
    if (!System || !System->stack_intervention || \
        !System->stack_intervention->top) {
        fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }

    InterventionNode *last_intervention = NULL;
    UnitQueueNode *unit_node = NULL;
    IncidentNode *node = NULL;

    while (System->stack_intervention->top) {
        last_intervention = pop(System);

        if (!last_intervention) {
            fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
            return;
        }

        if (strcmp(last_intervention->intervention.incident->status, \
            "solved") == 0)
            continue;
        break;
    }

    if (!last_intervention || \
        strcmp(last_intervention->intervention.incident->status, \
            "solved") == 0) {

        fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }

    remove_intervention(System, last_intervention);
    strcpy(last_intervention->intervention.incident->status, "queued");


    node = find_incident_node(System, last_intervention->intervention.incident);
    if (!node) {
        fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }

    enqueue_incident_front(System, node);
    last_intervention->intervention.unit->availability = 1;

    unit_node = malloc(sizeof(UnitQueueNode));
    if (!unit_node) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    unit_node->unit = last_intervention->intervention.unit;
    unit_node->next = NULL;

    if (!System->unit_queue->front) {
        System->unit_queue->front = unit_node;
        System->unit_queue->rear = unit_node;
    } else {
        System->unit_queue->rear->next = unit_node;
        System->unit_queue->rear = unit_node;
    }

    System->unit_queue->length++;
    free(last_intervention);
}

/* Prints the type and availability of the unit with the given ID. */
void show_unit(struct system *System, FILE *file_in, FILE *file_out)
{
    int id = 0, i = 0, found = 0;

    fscanf(file_in, "%d", &id);

    for (i = 0; i < System->num_Units; i++) {
        if (id != (System->units)[i].id) continue;
        else found = 1;

        fprintf(file_out, "Unit %d is type %c and is %s\n",\
             (System->units)[i].id, (System->units)[i].type, \
        (System->units)[i].availability ? "available" : "unavailable");
    }

    if (!found) fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
}


/*
 * Prints the priority, description and status of the incident with the
 * given ID.
 */
void show_incident(struct system *System, FILE *file_in, FILE *file_out)
{
    IncidentList sentinel = NULL;
    IncidentNode *copy = NULL;
    int id = 0;

    sentinel = System->incidents;
    if (!sentinel) {
        fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }

    fscanf(file_in, "%d", &id);
    copy = sentinel->next;

    while (copy != sentinel) {
        if (id == copy->incident.id) {
            fprintf(file_out, "Incident %d has %s priority, "
                "the following description: \"%s\" and is %s\n",\
            copy->incident.id, \
            copy->incident.priority, \
            copy->incident.description, \
            copy->incident.status);

            return;
        }

        copy = copy->next;
    }

    fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
}

/*
 * Prints all interventions in the order they were started, or a message if
 * there are none.
 */
void show_interventions(struct system *System, FILE *file_out)
{
    if (!System->interventions) {
        fprintf(file_out, "No intervention has been initiated\n");
        return;
    }

    InterventionList sentinel = NULL;
    InterventionNode *copy = NULL;

    sentinel = System->interventions;
    copy = sentinel->next;

    if (copy == sentinel) {
        fprintf(file_out, "No intervention has been initiated\n");
        return;
    }

    while (copy != sentinel) {
        fprintf(file_out, "Incident %d was assigned to unit %d, "
            "and has the following status: \"%s\"\n", \
            copy->intervention.incident->id, \
            copy->intervention.unit->id, \
            copy->intervention.incident->status);

        copy = copy->next;
    }
}

/*
 * Marks the given incident as "solved" and returns its unit to the
 * availability queue.
 */
void solved_incident(struct system *System, FILE *file_in, FILE *file_out)
{
    if (!System || !System->interventions) {
        fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
        return;
    }

    InterventionNode *curr = NULL;
    UnitQueueNode *new_unit_node = NULL;
    int id = 0;

    fscanf(file_in, "%d", &id);

    curr = System->interventions->next;

    while (curr != System->interventions) {
        if (curr->intervention.incident->id == id) {
            if (strcmp(curr->intervention.incident->status, \
                "intervened") != 0) {

                fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
                return;
            }

            strcpy(curr->intervention.incident->status, "solved");
            new_unit_node = malloc(sizeof(UnitQueueNode));
            if (!new_unit_node) {
                fprintf(stderr, "Memory allocation fail\n");
                exit(1);
            }

            curr->intervention.unit->availability = 1;

            new_unit_node->unit = curr->intervention.unit;
            new_unit_node->next = NULL;

            if (!System->unit_queue->front) {
                System->unit_queue->front = new_unit_node;
                System->unit_queue->rear = new_unit_node;
            } else {
                System->unit_queue->rear->next = new_unit_node;
                System->unit_queue->rear = new_unit_node;
            }

            System->unit_queue->length++;
            return;
        }

        curr = curr->next;
    }

    fprintf(file_out, "INVALID OPERATION! ERROR 404\n");
}

void free_incidents(IncidentList incidents)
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

void free_interventions(InterventionList intervention_list)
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

void free_stack(Stack_Intervention *stack_intervention)
{
    if (!stack_intervention) return;

    StackNode *curr = NULL, *temp = NULL;

    curr = stack_intervention->top;

    while (curr) {
        temp = curr;
        curr = curr->next;
        free(temp);
    }

    free(stack_intervention);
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
