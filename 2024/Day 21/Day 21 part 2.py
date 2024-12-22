from pathlib import Path
import time

mod_path = Path(__file__).parent
relative_path_1 = 'Day 21 input.txt'
src_path_1 = (mod_path / relative_path_1).resolve()
with open(src_path_1, "r") as a:
    input_lines = a.readlines()

def find_index(thing, grid):
    for fpos, line in enumerate(grid):
        for spos, char in enumerate(line):
            if char == thing:
                return (fpos, spos)

def move(direction, position):
    if direction == "^":
        return (position[0]-1, position[1])
    elif direction == ">":
        return (position[0], position[1]+1)
    elif direction == "v":
        return (position[0]+1, position[1])
    elif direction == "<":
        return (position[0], position[1]-1)
    else:
        raise ValueError
    

def valid(start, moves, keypad):
    new_pos = start
    for direction in moves:
        new_pos = move(direction, new_pos)
        if keypad[new_pos[0]][new_pos[1]] == " ":
            return False
    return True

path_lookup = {}
def find_path(start, end, keypad):
    if start == end:
        return "A"
    if (start, end, keypad) in path_lookup.keys():
        return path_lookup[(start, end, keypad)]
    x_offset = end[0]-start[0]
    y_offset = end[1]-start[1]
    if x_offset > 0:
        x_moves = "v"*x_offset
    elif x_offset < 0:
        x_moves = "^"*(x_offset*-1)
    else:
        x_moves = ""
    if y_offset > 0:
        y_moves = ">"*y_offset
    elif y_offset < 0:
        y_moves = "<"*(y_offset*-1)#has to be positive
    elif y_offset == 0:
        y_moves = ""
    if x_moves == "" or y_moves == "":
        possible = [x_moves+y_moves]
    else:
        if y_offset < 0 and valid(start, y_moves+x_moves, keypad):
            return y_moves+x_moves+"A"
        else:
            possible = [x_moves+y_moves, y_moves+x_moves]#assumption

    new_possible = []
    for route in possible:
        if valid(start, route, keypad):
            new_possible.append("".join(route)+"A")
    path_lookup[(start, end, keypad)] = new_possible[0]
    return new_possible[0]

def chunkify(path):
    return [i+"A" for i in path.split("A")[:-1]]

num_keypad = ("789", "456", "123", " 0A")
dir_keypad = (" ^A", "<v>")
num_positions = {}
dir_positions = {}
for i in "0123456789A":
    num_positions[i] = find_index(i, num_keypad)
for i in "<^>vA":
    dir_positions[i] = find_index(i, dir_keypad)
ans = 0
chunk_lookup = {}
for line in input_lines:
    current_moves = []
    to_visit_names = "A"+line.strip()#adding A because the robot starts at A
    to_visit_positions = [find_index(i, num_keypad) for i in to_visit_names]
    path = ""
    for pointer in range(len(to_visit_positions)-1):
        start = to_visit_positions[pointer]
        end = to_visit_positions[pointer+1]
        to_add = find_path(start, end, num_keypad)
        path = path + to_add
    chunks = chunkify(path)#last element of split is blank, since the sequence ends in A
    chunk_occurances = {i:chunks.count(i) for i in set(chunks)}
    for i in range(25):
        this_chunk_occurances = {}
        old = time.time()
        for chunk in chunk_occurances:
            try:
                to_add = chunkify(chunk_lookup[chunk])
            except KeyError:
                to_visit_names = "A"+chunk#adding A because the robot starts at A
                to_visit_positions = [dir_positions[i] for i in to_visit_names]
                this_chunk_path = ""
                for pointer in range(len(to_visit_positions)-1):
                    start = to_visit_positions[pointer]
                    end = to_visit_positions[pointer+1]
                    to_add = find_path(start, end, dir_keypad)
                    this_chunk_path = this_chunk_path+to_add
                chunk_lookup[chunk] = this_chunk_path
                to_add = chunkify(chunk_lookup[chunk])
            finally:
                for new_chunk in to_add:
                    if new_chunk in this_chunk_occurances:
                        this_chunk_occurances[new_chunk] += chunk_occurances[chunk]
                    else:
                        this_chunk_occurances[new_chunk] = chunk_occurances[chunk]
        chunk_occurances = this_chunk_occurances
        print(chunk_occurances)
        print(time.time()-old)
    total_length = sum(len(i)*chunk_occurances[i] for i in chunk_occurances)
    to_enter_num = int(line.strip()[:-1])
    to_add = to_enter_num*total_length
    ans += to_add
print(ans)

