# maze_solver.py
DIRECTIONS = ['N', 'E', 'S', 'W']
MOVE_VECTOR = {
    'N': (0, -1),
    'E': (1, 0),
    'S': (0, 1),
    'W': (-1, 0)
}
LEFT_TURN = {'N': 'W', 'W': 'S', 'S': 'E', 'E': 'N'}
RIGHT_TURN = {'N': 'E', 'E': 'S', 'S': 'W', 'W': 'N'}

class MazeSolver:
    def __init__(self, maze_grid):
        self.position = (0, 0)
        self.heading = 'E'
        self.maze = {}
        self.path_stack = []
        self.instructions = []
        self.grid = maze_grid
        self.found = False

    def _init_cell(self, pos):
        if pos not in self.maze:
            self.maze[pos] = {d: None for d in DIRECTIONS}

    def _get_absolute_dirs(self):
        return {
            'L': LEFT_TURN[self.heading],
            'F': self.heading,
            'R': RIGHT_TURN[self.heading]
        }

    def _get_next_position(self, direction):
        dx, dy = MOVE_VECTOR[direction]
        x, y = self.position
        return (x + dx, y + dy)

    def _at_destination(self):
        x, y = self.position
        return self.grid[y][x] == 2

    def decide_next_move(self, left, front, right):
        if self._at_destination():
            self.found = True
            return None

        self._init_cell(self.position)
        sensor_input = {'L': left, 'F': front, 'R': right}
        dir_map = self._get_absolute_dirs()

        for turn, is_wall in sensor_input.items():
            direction = dir_map[turn]
            if is_wall == 0:
                if self.maze[self.position][direction] is None:
                    self.maze[self.position][direction] = 0

        for turn in ['L', 'F', 'R']:
            direction = dir_map[turn]
            if self.maze[self.position].get(direction) == 0:
                self.maze[self.position][direction] = 1
                self.path_stack.append((self.position, self.heading))
                self.heading = direction
                self.position = self._get_next_position(direction)
                self.instructions.append(turn)
                return turn

        for turn in ['L', 'F', 'R']:
            direction = dir_map[turn]
            if self.maze[self.position].get(direction) == 1:
                self.maze[self.position][direction] = 2
                self.path_stack.append((self.position, self.heading))
                self.heading = direction
                self.position = self._get_next_position(direction)
                self.instructions.append(turn)
                return turn

        if self.path_stack:
            prev_pos, _ = self.path_stack.pop()
            for d in DIRECTIONS:
                if self._get_next_position(d) == prev_pos:
                    self.maze[self.position][d] = 2
                    self.heading = d
                    self.position = prev_pos
                    self.instructions.append('B')  # Optional: mark backtrack
                    return None  # You could modify this to turn properly

        return None
