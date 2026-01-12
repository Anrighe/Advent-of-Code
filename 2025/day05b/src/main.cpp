#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <sstream>
#include <format>


/**
 * @brief Represents an inclusive range of ingredient IDs
 */
class Range {
    
private:
    constexpr static char RANGE_DELIMITER = '-';

    long lower_range;
    long upper_range;

    /**
     * @brief Parses a string representation of a range
     * @param range A string representing a range, e.g., "3-5"
     * @return A pair containing the lower and upper bounds
     * Note: exits the program if the range does not contain exactly two numbers separated by '-'
     */
    std::pair<long, long> parse_range(const std::string range) {
        std::vector<std::string> ranges_to_return;
        std::string single_range;

        std::stringstream ss(range);

        while (std::getline(ss, single_range, RANGE_DELIMITER)) {
            ranges_to_return.emplace_back(single_range);
        }

        if (ranges_to_return.size() != 2) {
            std::cerr<<"Did not find exactly two values while parsing the range "<<range<<"\n";
            exit(1);
        }

        return std::make_pair(std::stol(ranges_to_return[0]), std::stol(ranges_to_return[1]));
    }

public:
    
    /**
     * @brief Constructs a Range from explicit bounds
     * @param lower_range Lower bound of the range (inclusive)
     * @param upper_range Upper bound of the range (inclusive)
     */
    Range(long lower_range, long upper_range): lower_range(lower_range), upper_range(upper_range) {}
    
    /**
     * @brief Constructs a Range by parsing a string
     * @param unparsed_range String representing a range, e.g., "10-14"
     */
    Range(std::string unparsed_range) {
        std::pair<long, long> parsed_range = parse_range(unparsed_range);
        lower_range = parsed_range.first;
        upper_range = parsed_range.second;
    }

    long get_lower_range() {
        return lower_range;
    }

    long get_upper_range() {
        return upper_range;
    }

    /**
     * @brief Checks if a value is within the range
     * @param value Ingredient ID to check
     * @return true if value is in [lower_range, upper_range], false otherwise
     */
    bool is_value_in_range(long value) { return value >= lower_range && value <= upper_range; }

    /**
     * @brief Returns a string representation of the range
     * @return A string in the format "[lower,upper]""
     */
    std::string to_string() { return std::format("[{},{}]", lower_range, upper_range); }

    /**
     * @brief Checks if two Range objects intersect
     * @param range The other range to check
     * @return true if the ranges intersect, false otherwise
     */
    bool do_ranges_intersect(Range range) {
        if ((lower_range >= range.get_lower_range() && upper_range >= range.get_upper_range()) || 
            (lower_range <= range.get_lower_range() && upper_range <= range.get_upper_range()) || 
            (lower_range <= range.get_lower_range() && upper_range >= range.get_upper_range()) || 
            (lower_range >= range.get_lower_range() && upper_range <= range.get_upper_range())) {
                return true;
        }
        return false;
    }
};


/**
 * @brief Reads the ingredient database and counts fresh ingredients.
 * The input file format:
 * 1. Lines of fresh ingredient ID ranges (e.g., "3-5")
 * 2. A blank line
 * 3. Lines of available ingredient IDs
 * @param pathToFile Path to the input file
 * @return The number of available ingredients that are fresh
 */
long get_available_ingredients(const std::string &pathToFile)
{
    std::ifstream file(pathToFile);
    if (!file.is_open()) {
        std::cerr<<"Failed to open file.\n";
        return 1;
    }

    long available_ingredients = 0;

    std::string line;
    std::vector<Range> ranges;

    // Parse ranges
    while (std::getline(file, line) && !line.empty()) {
        ranges.emplace_back(Range(line));
    }

    file.close();

    for (Range &range : ranges) {
        range.
    }



    return available_ingredients;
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

    const long available_ingredients = get_available_ingredients(argv[1]);
    std::cout<<"There are "<<available_ingredients<<" available ingredients\n";
    return 0;
}