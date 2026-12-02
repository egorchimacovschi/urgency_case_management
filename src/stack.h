/*
 * stack.h - Intervention history stack
 */

#ifndef STACK_H
#define STACK_H

#include "structs.h"

void init_stack(struct system *System);
void push(struct system *System, InterventionNode *interventionNode);
InterventionNode *pop(struct system *System);
void free_stack(Stack_Intervention *stack_intervention);

#endif
