#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <format>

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
        std::string err_msg = std::format("The file '{}' is missing!", file_name);
        throw std::runtime_error(err_msg);
    }
    return lines;
}

bool is_line_illegible(std::string line){
    for (char c : line){
        if (c != '?') {
            return false;
        }
    }
    return true;
}

bool is_incomplete_barcode(std::string line){
    for (char c : line){
        if (c == '?') {
            return true;
        }
    }
    return false;
}

char get_most_used_char(std::string line) {
    char most_used;

    return most_used;
}

/*
re-imagines the barcodes missing-letters in the most optimal way, as to use the least repetitions for its creation.
*/
std::string fill_barcode(std::string line){
    if (is_incomplete_barcode(line)) {
        // insert most used char or something (maybe try that and then try other ideas until the output of 'get_barcode_pattern(barcode)' is the smallest)
        return "test1";
    }
    return line;
}

/*
Creates a test_str out of the barcodes increasing substr & checks weather the barcode is a substring of it. 
Ex: 
barcode: rgbrgb, 
test_str: rgbrgbrgbrgbrgb, 
is_substr: true
*/
std::string get_barcode_pattern(std::string barcode){
    std::string pattern = "";
    for (char c : barcode){
        pattern += c;
        
        std::string pattern_test = "";
        for (int i=0; i<8; i++){
            pattern_test.append(pattern);
        }

        if (pattern_test.find(barcode) != std::string::npos){
            printf("used pattern: %s\n", pattern.c_str());
            return pattern;
        }

    }
    return pattern;
}

/*
finds the repeating sequence and calcs the amount of repetitions needed, to re-create the OG-string.
*/
int get_barcode_instructions(std::string barcode) {
    std::string pattern = get_barcode_pattern(barcode);

    std::string pattern_test = "";
    for (int i=0; i<barcode.size(); i++){ // the pattern could be as long as the string itself, if the there isnt an actual pattern.
        pattern_test.append(pattern);
        if (pattern_test.find(barcode) != std::string::npos) {
                return i;
        }
    }

    return -1;
}

int part_01(){
    std::vector<std::string> lines = get_lines("input_test.txt"); // sum sollte = 16 sein (3 + 2 + 5 + 4 + 1 + 1)
    
    for (std::string l : lines){
        std::string barcode = fill_barcode(l);    

        printf("original: '%s', filled: %s, instructions: %i\n\n", l.c_str(), barcode.c_str(), get_barcode_instructions(barcode));
    }
    return 0;
}

int main() {
    printf("Part_01: Total required instructions: %i\n", part_01());
    return 0;
}