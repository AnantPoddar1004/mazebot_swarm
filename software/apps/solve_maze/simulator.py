from maze_solver import MazeSolver

def load_maze(filename):
    with open(filename, 'r') as f:
        return [[int(c) for c in line.strip()] for line in f.readlines()]

def get_sensor_data(grid, pos, heading):
    directions = {
        'N': ['W', 'N', 'E'],
        'E': ['N', 'E', 'S'],
        'S': ['E', 'S', 'W'],
        'W': ['S', 'W', 'N']
    }
    MOVE_VECTOR = {
        'N': (0, -1), 'E': (1, 0), 'S': (0, 1), 'W': (-1, 0)
    }
    height, width = len(grid), len(grid[0])
    sensors = {}
    for label, dir in zip(['L', 'F', 'R'], directions[heading]):
        dx, dy = MOVE_VECTOR[dir]
        x, y = pos[0] + dx, pos[1] + dy
        if 0 <= x < width and 0 <= y < height:
            sensors[label] = 0 if grid[y][x] != 1 else 1
        else:
            sensors[label] = 1  # wall at boundary
    return sensors['L'], sensors['F'], sensors['R']

def run_simulation(filename):
    maze = load_maze(filename)
    solver = MazeSolver(maze)

    step = 0
    while not solver.found:
        l, f, r = get_sensor_data(maze, solver.position, solver.heading)
        move = solver.decide_next_move(l, f, r)
        if move is None and solver.found:
            break
        elif move is None:
            print("Dead end encountered or backtracking.")
        step += 1
        if step > 1000:
            print("Exceeded step limit. Possible infinite loop.")
            break

    print("Reached destination!" if solver.found else "Did not reach destination.")
    print("Instructions followed:")
    print(' -> '.join(solver.instructions))

# Run
if __name__ == '__main__':
    run_simulation('maze2.txt')
