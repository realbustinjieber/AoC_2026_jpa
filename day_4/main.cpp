#include <algorithm>
#include <cstdio>
#include <fstream>
#include <stdexcept>
#include <string>
#include <vector>

/*
Objective: 
1. Repair all barcodes! each line is a barcode; 
    - '?' => illegible color, that can be replaced by any color available (roygbv)
2. print the barcode via the shortest-sequence possible 
    - rgbrgbrgbr => rgb * 3 (=4-1, because the last rgb would be cut off "rgb" => 'r')
*/

std::vector<std::string> get_lines(std::string file_name){
    std::ifstream file(file_name);
    std::vector<std::string> lines;
    std::string line;

    char c;
    if (file.is_open()){
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
    }else{
        std::string err_msg = "lel"; //std::format("The file '{}' is missing!", file_name);
        throw std::runtime_error(err_msg);
    }
    return lines;
}

// this is precisely the way you would do this by hand ; i was just really dumb and overcomplicated EVERYTHING
int get_shortest_pattern(std::string barcode){
    for (int length=1; length<=barcode.length(); length++){ //creates increasingly long patterns

        bool found_pattern = true;
        std::string pattern(length, '?'); // creates pattern with '?' the size of length

        for (int i=0; i<barcode.length(); i++){ //iterates through every char in the og-barcode and checks wether it is valid in the current pattern-length / group
            const char& next_char = barcode[i];
            
            if (next_char == '?') continue;
            int position = i % length;

            if (pattern[position] == '?'){
                pattern[position] = next_char;
            }else if (pattern[position] != next_char){
                found_pattern = false;
                break;
            }
        }
        if (found_pattern) {
            return length;
        }
    }
    return barcode.size(); //fallback
}

int get_instructions(const std::vector<std::string>& lines){
        int required_instructions = 0;

        for (const std::string& l : lines){
            required_instructions += get_shortest_pattern(l);
        }

        return required_instructions;
}

int test(){
    std::vector<std::string> lines = get_lines("input_test.txt"); // sum sollte = 16 sein (3 + 2 + 5 + 4 + 1 + 1)

    return get_instructions(lines);
}

int part_01(){
    std::vector<std::string> lines = get_lines("input_part01.txt"); // sum sollte = 16 sein (3 + 2 + 5 + 4 + 1 + 1)

    return get_instructions(lines);
}

int part_02(){
    std::vector<std::string> lines = get_lines("input_part02.txt"); // sum sollte = 16 sein (3 + 2 + 5 + 4 + 1 + 1)

    return get_instructions(lines);
}


int main() {
    printf("Test: Total required instructions: %i\n", test());
    printf("Part_01: Total required instructions: %i\n", part_01());
    printf("Part_02: Total required instructions: %i\n", part_02());

    return 0;
}