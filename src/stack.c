/*
 * stack.c - Intervention history stack
 */

#include "stack.h"

void init_stack(struct system *System)
{
    System->stack_intervention = malloc(sizeof(Stack_Intervention));
    if (!System->stack_intervention) {
        fprintf(stderr, "Memory allocation fail\n");
        exit(1);
    }

    System->stack_intervention->top = NULL;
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

void free_stack(Stack_Intervention *stack_intervention)
{
    if (!stack_intervention)
        return;

    StackNode *curr = NULL, *temp = NULL;

    curr = stack_intervention->top;

    while (curr) {
        temp = curr;
        curr = curr->next;
        free(temp);
    }

    free(stack_intervention);
}
