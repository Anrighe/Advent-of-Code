#include <iostream>
#include <fstream>
#include <string>
#include <vector>

constexpr char EMPTY_CELL = '.';
constexpr char PAPER_ROLL_CELL = '@';
constexpr int MAXIMUM_ADJACENT_ROLLS_TO_BE_ACCESSIBLE = 4;

/**
 * @brief Determines the dimensions of the input grid.
 * The number of rows is determined by counting lines in the file.
 *  The number of columns is determined by the length of the longest line.
 *   The file stream position is restored before returning
 * @param file Input file stream
 * @return std::pair<int, int> Pair containing {rows, columns}
 */
std::pair<int, int> get_input_dimensions(std::ifstream &file)
{
    int rows = 0;
    int columns = 0;
    std::string line;
    std::streampos original_pos = file.tellg();

    while (std::getline(file, line)) {
        ++rows;
        if (line.length() > static_cast<std::size_t>(columns)) {
            columns = line.length();
        }
    }

    file.clear(); // Clear EOF flag
    file.seekg(original_pos); // Return to original position

    return {rows, columns};
}

/**
 * @brief Determines whether a paper roll is currently accessible by a forklift.
 * A paper roll is considered accessible if fewer than four of the eight surrounding cells (orthogonal and diagonal neighbors) 
 *  contain other paper rolls, based on the current state of the grid.
 * @param matrix The 2D grid representing the paper roll layout
 * @param current_row Row index of the roll being evaluated
 * @param current_column Column index of the roll being evaluated
 * @param total_rows Total number of rows in the grid
 * @param total_columns Total number of columns in the grid
 * @return true if the roll is accessible under the adjacency rules
 * @return false otherwise
 */
bool is_paper_roll_accessible(
    const std::vector<std::vector<char>> &matrix, 
    int current_row, 
    int current_column, 
    int total_rows, 
    int total_columns
) {
    int adjacent_rolls = 0;

    // Check row above (left to right)
    for (int column = current_column - 1; column < current_column + 2; ++column) {
        if (column >= 0 && column < total_columns && current_row - 1 >= 0 && matrix[current_row - 1][column] == PAPER_ROLL_CELL) {
            ++adjacent_rolls;

            if (adjacent_rolls >= MAXIMUM_ADJACENT_ROLLS_TO_BE_ACCESSIBLE) {
                return false;
            }
        }
    }

    // Check row below (left to right)
    for (int column = current_column - 1; column < current_column + 2; ++column) {
        if (column >= 0 && column < total_columns && current_row + 1 < total_rows && matrix[current_row + 1][column] == PAPER_ROLL_CELL) {
            ++adjacent_rolls;
            if (adjacent_rolls >= MAXIMUM_ADJACENT_ROLLS_TO_BE_ACCESSIBLE) {
                return false;
            }
        }
    }

    // Check left
    if (current_column > 0 && matrix[current_row][current_column - 1] == PAPER_ROLL_CELL) {
        ++adjacent_rolls;
        if (adjacent_rolls >= MAXIMUM_ADJACENT_ROLLS_TO_BE_ACCESSIBLE) {
            return false;
        }
    }

    // Check right
    if (current_column < total_columns - 1 && matrix[current_row][current_column + 1] == PAPER_ROLL_CELL) {
        ++adjacent_rolls;
        if (adjacent_rolls >= MAXIMUM_ADJACENT_ROLLS_TO_BE_ACCESSIBLE) {
            return false;
        }
    }

    return true;
}


/**
 * @brief Computes the total number of paper rolls that can be removed.
 * The input file is loaded into a 2D grid. The algorithm repeatedly scans the grid and removes all paper 
 *  rolls that are accessible by a forklift under the adjacency rules. This process is repeated until a full pass
 *   over the grid removes no additional rolls.
 * @param pathToFile Path to the puzzle input file
 * @return int Total number of paper rolls removed
 */
int get_accessible_paper_rolls(const std::string &pathToFile)
{
    std::ifstream file(pathToFile);
    if (!file.is_open()) {
        std::cerr<<"Failed to open file.\n";
        return 1;
    }

    int accessible_paper_rolls = 0;

    std::pair<int, int> dimensions = get_input_dimensions(file);
    int rows = dimensions.first;
    int columns = dimensions.second;

    std::vector<std::vector<char>> matrix(rows, std::vector<char>(columns, EMPTY_CELL));

    std::string line;
    int current_row = 0;

    while (std::getline(file, line)) {
        for (std::size_t i = 0; i < line.length(); ++i) {
            matrix[current_row][i] = line[i];
        }
        ++current_row;
    }

    file.close();

    bool any_roll_removed_in_iteration  = true;

    while (any_roll_removed_in_iteration ) {
        any_roll_removed_in_iteration  = false;
        for (int row = 0; row < rows; ++row) {
            for (int column = 0; column < columns; ++column) {
                if (matrix[row][column] == PAPER_ROLL_CELL && is_paper_roll_accessible(matrix, row, column, rows, columns)) {
                    any_roll_removed_in_iteration  = true;
                    matrix[row][column] = EMPTY_CELL;
                    ++accessible_paper_rolls;
                }
            }
        }
    }

    return accessible_paper_rolls;
}

/**
 * @param argv The first argument is the path of the input file 
 */
int main(int argc, char *argv[])
{
    if (argc < 2) {
        std::cerr<<"Usage: "<<(argc > 0 ? argv[0] : "program")<<" <input-file>\n";
        return 1;
    }

    const long accessible_paper_rolls = get_accessible_paper_rolls(argv[1]);
    std::cout<<"There are "<<accessible_paper_rolls<<" rolls of paper that can be accessed by a forklift\n";
    return 0;
}