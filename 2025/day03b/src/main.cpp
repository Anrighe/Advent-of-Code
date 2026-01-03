#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <algorithm>
#include <stack>

/**
 * A representation for a single battery bank encoded as a string of digits
 */
class BatteryBank {
    static constexpr std::size_t CELL_TO_TURN_ON = 12;
    static constexpr int MAXIMUM_CELL_VALUE = 9;
    static constexpr int BATTERY_CELL_LENGTH = 15;

    private:
        std::string battery_digits;
        std::stack<int> stack;

        /**
         * Returns the integer value of the battery digit at the given index
         * @param index Index of the battery digit
         * @return Integer value of the battery digit
         */
        int get_battery_digits_value_at_index(const int index) {
            return battery_digits[index] - '0';
        }

    public:
        /**
         * Returns the raw battery content string
         * @return Battery digit string
         */
        std::string get_battery_digits() { return battery_digits; }

        /**
         * Constructs a BatteryBank from a digit string
         * @param content String of digits representing battery joltages
         */
        BatteryBank(const std::string battery_digits): battery_digits(battery_digits) {}

        

        /**
         * Computes the maximum 12-digit joltage that can be formed by turning on exactly 12 cells
         * @return Largest possible joltage for the bank
         */
        long get_largest_possible_joltage() {
            int battery_digits_size = battery_digits.size();
            int cells_to_remove = battery_digits_size - CELL_TO_TURN_ON;

            for (int index = 0; index < battery_digits_size; ++index) {
                int digit = battery_digits[index] - '0';

                // Pop smaller digits from the stack if we still can remove
                while (!stack.empty() && stack.top() < digit && cells_to_remove > 0) {
                    stack.pop();
                    --cells_to_remove;
                }
                stack.push(digit);
            }

            // If stack is longer than CELL_TO_TURN_ON, remove extra digits from the top
            while (stack.size() > CELL_TO_TURN_ON) {
                stack.pop();
            }

            long largest_possible_joltage = 0L;
            unsigned long unit = 1L;

            while (!stack.empty()) {
                int top_element = stack.top();
                largest_possible_joltage += (top_element * unit);
                unit *= 10L;
                stack.pop();
            }

            return largest_possible_joltage;
        }
};

/**
 * Reads an input file and computes the sum of the largest possible joltage from each battery bank (one per line)
 * @param pathToFile Path to the input text file
 * @return Sum of maximum joltages across all banks
 */
long get_largest_possible_joltage_sum(const std::string &pathToFile)
{
    std::ifstream file(pathToFile);
    if (!file.is_open()) {
        std::cerr<<"Failed to open file.\n";
        return 1;
    }

    long largest_possible_joltage_sum = 0L;

    try {
        std::string line;

        while (std::getline(file, line)) {
            BatteryBank battery_bank = BatteryBank(line);
            largest_possible_joltage_sum += battery_bank.get_largest_possible_joltage();
        }

    } catch(const std::exception& e) {
        std::cerr<<e.what();
        exit(-1);
    }

    file.close();
    return largest_possible_joltage_sum;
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

    const long largest_possible_joltage_sum = get_largest_possible_joltage_sum(argv[1]);
    std::cout<<"The sum of each largest possible joltage: "<<largest_possible_joltage_sum<<std::endl;
    return 0;
}