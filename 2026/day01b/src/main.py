import sys

def print_red(printable: str):
    '''Prints the given string in red'''
    print(f'\033[91m{printable}\033[0m')

def print_green(printable: str):
    '''Prints the given string in green'''
    print(f'\033[32m{printable}\033[0m')

def find_three_least_common_ids(filename: str):
    '''
    Finds the three least common values in the file.
    The file contains a numbered list with an integer on each line.

    Args:
        filename (str): The name of the file to read from.

    Returns:
        list: A list containing the three least common values in the file
    '''
    occurrences = {}

    with open(filename, 'r') as f:
        lines = f.read().splitlines()
        for line in lines:            
            if line:
                try:
                    value = int(line.strip())
                    if not value in occurrences.keys():
                        occurrences[value] = 1
                    else:
                        occurrences[value] += 1
                except Exception as e:
                    print_red(f'Could not convert the value "{line}" into an integer')
                    raise e

    sorted_occurrences = dict(sorted(occurrences.items(), key=lambda item: item[1], reverse=False))
    return list(sorted_occurrences)[:3]

def main(*args):
    if args and len(args[0]) <= 0:
        print_red('Cannot proceed without specifying a file to read from. Usage: py main.py <input_file>')
        return

    filename = args[0][0]
    three_least_common_occurrences = find_three_least_common_ids(filename)
    print(f'Three least common occurrences: {three_least_common_occurrences}')

    result = three_least_common_occurrences[0] * three_least_common_occurrences[1] * three_least_common_occurrences[2]
    print_green(f'The result is: {result}')

if __name__ == '__main__':
    main(sys.argv[1:])
