#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <format>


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

int get_elements_per_row(std::ifstream &file) {
    int element_per_row = 0;

    while ()

    return element_per_row;
}


/**
 * @param pathToFile Path to the input file
 * @return The number of unique ingredient IDs considered fresh
 */
long calculate_sum_of_all_problems(const std::string &pathToFile)
{
    std::ifstream file(pathToFile);
    if (!file.is_open()) {
        std::cerr<<"Failed to open file.\n";
        return 1;
    }

    std::pair<int,int> dimensions = get_input_dimensions(file);
    int file_rows = dimensions.first;
    int file_columns = dimensions.second;

    std::vector<std::vector<long>> matrix;

    std::string line = "";

    while (std::getline(file, line)) {

        std::cout<<line<<"\n";
    }

    return 0L;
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

    const long sum_of_all_problems = calculate_sum_of_all_problems(argv[1]);
    std::cout<<"The sum of all problems is "<<sum_of_all_problems<<"\n";
    return 0;
}