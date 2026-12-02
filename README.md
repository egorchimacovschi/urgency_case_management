# Urgency Case Management

## Description

A 112 emergency call management system written in C. It keeps track of incidents, response units and interventions, and decides which unit goes to which incident, always serving the highest-priority case first.

Everything is built from scratch on top of classic data structures (linked lists, queues, a stack) with no external libraries.

## Features

- Register incidents with a priority (high, medium, low) and a free-text description
- Dispatch the first available response unit to the most urgent waiting incident
- Mark incidents as solved and release their unit
- Undo the last dispatch, restoring both the incident and the unit
- Query the state of any unit, any incident, or the full intervention history

## Build and Run

Requirements:

- gcc
- make

Build and run:

```bash
git clone https://github.com/egorchimacovschi/urgency_case_management.git
cd urgency_case_management

make build                               # compiles to ./urgency_cases
make run                                 # runs examples/sample.in

./urgency_cases <input_file> [output_file]
```

If no output file is given, results are printed to the terminal.

## Input Format

```
<number of units>
<unit id> <unit type>        (one line per unit)
<number of commands>
<command>                    (one line per command)
```

## Commands

| Command | What it does |
| --- | --- |
| `ADD_INCIDENT <id> <priority> "<description>"` | Registers a new incident and queues it by priority |
| `DISPATCH` | Assigns the first available unit to the most urgent queued incident |
| `UNDO_LAST_DISPATCH` | Cancels the most recent intervention that is not solved yet |
| `SOLVED_INCIDENT <id>` | Marks an intervened incident as solved and frees its unit |
| `CHECK_UNITS_AVAILABILITY` | Prints how many units are currently available |
| `SHOW_UNIT <id>` | Prints a unit's type and availability |
| `SHOW_INCIDENT <id>` | Prints an incident's priority, description and status |
| `SHOW_INTERVENTIONS` | Lists all interventions in the order they started |

Operations that cannot be carried out (unknown id, nothing to dispatch, nothing to undo, …) print `INVALID OPERATION! ERROR 404`. Unrecognised commands are ignored.

An incident goes through three statuses: `queued` → `intervened` → `solved`.

## Example

`examples/sample.in`

```
3
1 A
2 B
3 C
11
SHOW_INTERVENTIONS
ADD_INCIDENT 1 high "fire in building"
ADD_INCIDENT 2 medium "car accident"
ADD_INCIDENT 3 low "noise complaint"
DISPATCH
DISPATCH
SHOW_INTERVENTIONS
SOLVED_INCIDENT 1
UNDO_LAST_DISPATCH
SHOW_INCIDENT 2
CHECK_UNITS_AVAILABILITY
```

Output

```
No intervention has been initiated
Incident 1 was assigned to unit 1, and has the following status: "intervened"
Incident 2 was assigned to unit 2, and has the following status: "intervened"
Incident 2 has medium priority, the following description: "car accident" and is queued
Number of available units: 3
```

Incident 1 (high) is dispatched first, then incident 2 (medium). Incident 1 is then solved, which frees unit 1. `UNDO_LAST_DISPATCH` cancels the most recent dispatch, so incident 2 goes back to the front of its queue (it is `queued` again) and unit 2 becomes available, leaving all three units free.

## Project Structure

```
urgency_case_management/
├── src/
│   ├── main.c            # entry point: argument handling and program flow
│   ├── system.c          # system initialisation and cleanup
│   ├── system.h
│   ├── queue.c           # priority queues and availability queue
│   ├── queue.h
│   ├── stack.c           # intervention history stack
│   ├── stack.h
│   ├── commands.c        # command dispatch and handlers
│   ├── commands.h
│   └── structs.h         # data structure definitions
├── tests/
│   ├── input/            # test cases
│   ├── expected/         # expected output of each test case
│   └── run_tests.sh      # compares actual and expected output
├── examples/
│   └── sample.in
├── .gitignore
├── LICENSE
├── Makefile
└── README.md
```

## Data Structures

| Structure | Used for |
| --- | --- |
| Array of structs | Response units (id, type, availability) |
| Circular doubly linked list with sentinel | All incidents |
| Circular doubly linked list with sentinel | All interventions, in start order |
| 3 FIFO queues (high / medium / low) | Waiting incidents, one queue per priority |
| FIFO queue | Units that are currently available |
| Stack | Intervention history, used by `UNDO_LAST_DISPATCH` |

`ADD_INCIDENT` and `DISPATCH` run in constant time: the sentinel gives O(1) appends to the lists, and queue and stack operations only touch their ends.

## Implementation Notes

- Sentinel nodes. Both circular lists use a dummy node, so inserting or removing never has to special-case an empty list or the head.
- Priority handling. `DISPATCH` looks at the `high` queue first, then `medium`, then `low`, and pairs the chosen incident with the unit at the front of the availability queue.
- `UNDO_LAST_DISPATCH`. This was the trickiest operation. The stack can contain interventions that have already been solved in the meantime, so it pops and skips those until it finds an active one. That intervention is removed from the list, its incident returns to the front of its queue, and its unit goes back to the availability queue. If no active intervention is left, it reports an error.

## Limitations

- Incident descriptions are read into a fixed buffer, so they are limited to roughly 95 characters.
- Priorities must be exactly `low`, `medium` or `high`.

## Tests

```bash
make test     # runs every case in tests/input and compares with tests/expected
make clean
```

## License

This project is licensed under the MIT License. See `LICENSE` for details.

## Author

[Egor Chimacovschi](https://github.com/egorchimacovschi)

## Repository Details
Description: Emergency call dispatch system in C, built with linked lists, queues and a stack. Prioritizes incidents, assigns units and supports undo.
Topics: c, data-structures, linked-list, queue, stack, priority-queue, simulation, emergency-dispatch, makefile, command-line
