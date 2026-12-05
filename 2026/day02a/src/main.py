import sys
from enum import Enum
from functools import lru_cache

def color_red(colorable: str):
    '''Colors the given string in red'''
    return f'\033[91m{colorable}\033[0m'

def color_green(colorable: str):
    '''Colors the given string in green'''
    return f'\033[32m{colorable}\033[0m'

def print_red(printable: str):
    '''Prints the given string in red'''
    print(color_red(printable))

def print_green(printable: str):
    '''Prints the given string in green'''
    print(color_green(printable))

def get_file_content(filename: str):
    with open(filename, 'r') as f:
        return f.read()
            
class WaypointColor(Enum):
    '''An enumeration of possible waypoint colors'''
    RED = 'r'
    ORANGE = 'o'
    YELLOW = 'y'
    GREEN = 'g'
    BLUE = 'b'
    VIOLET = 'v'

    @classmethod
    @lru_cache()
    def values(cls) -> set[str]:
        '''Returns a set of all possible waypoint colors'''
        return {member.value for member in cls}

class Waypoint:
    '''
    A class representing a waypoint which always has a following waypoint.
    Multiple waypoints form a repeating path of waypoints. 
    '''

    def __init__(self, waypoint_color: WaypointColor):
        if not isinstance(waypoint_color, WaypointColor):
            raise TypeError(f'Expected WaypointColor enum, got {type(waypoint_color).__name__}: {waypoint_color}')
        self._waypoint_color = waypoint_color

    def get_waypoint_color(self) -> WaypointColor:
        '''Returns the color of the waypoint'''
        return self._waypoint_color
    
    def get_next_waypoint(self):
        '''Returns the next waypoint in the circular list of waypoints'''
        return self._next_waypoint

    def set_next_waypoint(self, next_waypoint: Waypoint):
        '''Sets the next waypoint in the circular list of waypoints'''
        self._next_waypoint = next_waypoint

class CircularWaypoints:
    '''Data structure representing a circular list of waypoints'''
    def __init__(self, waypoint_sequence: str):
        if not waypoint_sequence:
            print_red(f'Waypoint sequence cannot be None nor empty: {waypoint_sequence}')
            raise TypeError

        self._ptr = None
        self._waypoint = None

        for character in waypoint_sequence:

            # If this is the first waypoint, the pointer is set to it to indicate the start of the circular list
            if self._waypoint is None:
                self._waypoint = Waypoint(WaypointColor(character))
                self._ptr = self._waypoint
            else:
                next_waypoint = Waypoint(WaypointColor(character))
                self._waypoint.set_next_waypoint(next_waypoint)
                self._waypoint = next_waypoint

        self._waypoint.set_next_waypoint(self._ptr)

    def get_ptr(self):
        '''Returns the current pointer'''
        return self._ptr

    def peek(self):
        '''Returns the next waypoint without moving the pointer'''
        return self._ptr.get_next_waypoint()

    def next(self):
        '''Moves the pointer to the next waypoint and returns it'''
        self._ptr = self.peek()
        return self._ptr

def execute_program(circular_waypoints: CircularWaypoints, program: str) -> int:
    '''Executes the given program on the given circular waypoints and returns the distance travelled by the robot'''
    if not circular_waypoints:
        raise TypeError(f'Invalid Circular Waypoint: cannot execute program')
    if not program:
        raise TypeError(f'Invalid Program: cannot be executed')

    distance_travelled = 0
    from_last = 0

    for character in program:
        waypoint_color = WaypointColor(WaypointColor(character))

        while circular_waypoints.peek().get_waypoint_color() != waypoint_color:
            circular_waypoints.next()
            distance_travelled += 1

        # If the next waypoint is the needed one, the robot must still travel to it, so the pointer is moved to the next one
        circular_waypoints.next()
        distance_travelled += 1

        print_green(f'Robot travels distance {from_last} to next {waypoint_color} waypoint')
        from_last = 0

    return distance_travelled

def main(*args):
    if args and len(args[0]) != 2:
        raise TypeError('Cannot proceed without specifying a file to read from. Usage: py main.py <waypoints_filename> <program_filename>')

    waypoints_filename = args[0][0]
    program_filename = args[0][1]

    circular_waypoints = CircularWaypoints(get_file_content(waypoints_filename))
    program = get_file_content(program_filename)
    distance_travelled = execute_program(circular_waypoints, program)

    print_green(f'The result is: {distance_travelled}')

if __name__ == '__main__':
    main(sys.argv[1:])