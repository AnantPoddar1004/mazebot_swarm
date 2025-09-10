#ifndef MAZE_SOLVER_H
#define MAZE_SOLVER_H

#define MAZE_SIZE 6
#define MAX_INSTRUCTIONS 100

typedef enum {NORTH = 0, EAST, SOUTH, WEST} Direction;

typedef struct {
    int x, y;
    Direction heading;
} Position;

void maze_solver_init(void);
char decide_next_move(uint8_t left, uint8_t front, uint8_t right);
void print_instructions(void);

const char* get_instruction_sequence(void);
int get_instruction_count(void);
Position get_current_position(void);  

#endif 
