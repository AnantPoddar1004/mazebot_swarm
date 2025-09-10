// #include "maze_solver.h"
// #include <stdio.h>

// typedef struct {
//     int visits[4];  // 0 = never, 1 = once, 2 = twice
// } Cell;

// static Cell maze[MAZE_SIZE][MAZE_SIZE];
// static Position stack[MAX_INSTRUCTIONS];
// static int stack_top = -1;

// static char instructions[MAX_INSTRUCTIONS];
// static int instruction_count = 0;

// static Position current = {0, 0, EAST};

// static const int dx[4] = {0, 1, 0, -1};   // N, E, S, W
// static const int dy[4] = {-1, 0, 1, 0};   // N, E, S, W

// static Direction left_dir(Direction d)  { return (d + 3) % 4; }
// static Direction right_dir(Direction d) { return (d + 1) % 4; }

// static void push(Position p) {
//     if (stack_top + 1 < MAX_INSTRUCTIONS) {
//         stack[++stack_top] = p;
//     }
// }

// static Position pop() {
//     if (stack_top >= 0)
//         return stack[stack_top--];
//     Position null = {-1, -1, 0};
//     return null;
// }

// static char dir_to_char(Direction from, Direction to) {
//     if ((from + 1) % 4 == to) return 'R';
//     if ((from + 3) % 4 == to) return 'L';
//     if (from == to) return 'F';
//     return 'B';
// }

// static void move_to(Direction dir) {
//     maze[current.y][current.x].visits[dir]++;
//     push(current);

//     current.x += dx[dir];
//     current.y += dy[dir];
//     instructions[instruction_count++] = dir_to_char(current.heading, dir);
//     current.heading = dir;
// }

// void maze_solver_init(void) {
//     stack_top = -1;
//     instruction_count = 0;
//     current.x = 0;
//     current.y = 0;
//     current.heading = EAST;

//     for (int y = 0; y < MAZE_SIZE; y++)
//         for (int x = 0; x < MAZE_SIZE; x++)
//             for (int d = 0; d < 4; d++)
//                 maze[y][x].visits[d] = 0;
// }

// char decide_next_move(uint8_t left, uint8_t front, uint8_t right) {
//     Direction directions[3] = {
//         left_dir(current.heading),
//         current.heading,
//         right_dir(current.heading)
//     };

//     int sensor_vals[3] = {left, front, right};
//     int min_visits = 999;
//     Direction best_dir = NORTH;

//     // Find open direction with minimum visits
//     for (int i = 0; i < 3; i++) {
//         if (sensor_vals[i] == 0) {
//             int v = maze[current.y][current.x].visits[directions[i]];
//             if (v < min_visits) {
//                 min_visits = v;
//                 best_dir = directions[i];
//             }
//         }
//     }

//     move_to(best_dir);
//     return instructions[instruction_count - 1];

//     // Backtrack
//     if (stack_top >= 0) {
//         Position prev = pop();
//         for (int d = 0; d < 4; d++) {
//             if (current.x + dx[d] == prev.x && current.y + dy[d] == prev.y) {
//                 current.x = prev.x;
//                 current.y = prev.y;
//                 current.heading = d;
//                 instructions[instruction_count++] = 'B';
//                 return 'B';
//             }
//         }
//     }

//     return 'X';  // All paths explored
// }


// void print_instructions(void) {
//     printf("Instructions followed:\n");
//     for (int i = 0; i < instruction_count; i++)
//         printf("%c ", instructions[i]);
//     printf("\n");
// }

// const char* get_instruction_sequence(void) {
//     return instructions;
// }

// int get_instruction_count(void) {
//     return instruction_count;
// }

// Position get_current_position(void) {
//     return current;
// }
