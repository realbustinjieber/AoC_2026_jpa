#include <algorithm>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>
#include <format>
#include <cmath>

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

std::string get_present_chars(std::string line) {
    std::string present_chars;

    for (char c : line){
        if (c != '?') {
            present_chars += c;
        }
    }
    return present_chars;
}
int count_hidden_chars(std::string line) {
    int hidden_chars = 0;
    for (char c : line){
        if (c == '?') {
            hidden_chars++;
        }
    }
    return hidden_chars;    
}

/*
Used when theres a already working / filled barcode!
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
            return pattern;
        }

    }
    return pattern; 
}

std::string im_deeply_uncreative(std::string line){
    std::string present_chars = get_present_chars(line);
    std::string barcode = line;

    printf("(debug of shame) current complexity: %i^%i \n", present_chars.size(), count_hidden_chars(line));
    
    std::string best_barcode = "";
    int best_size = line.size();

    for (int i=0; i<std::pow(present_chars.size(), count_hidden_chars(line)); i++){
        barcode = line;
        int zaehler = i;

        for (char& c : barcode){
            if (c == '?') {
                c = present_chars[zaehler % present_chars.size()];
                zaehler /= present_chars.size();
            }
        }

        int curr_size =  get_barcode_pattern(barcode).size();
        if (curr_size <= best_size) {
            best_barcode = barcode;
            best_size = curr_size;
        }
    }

    return best_barcode;
}

/*
re-imagines the barcodes missing-letters in the most optimal way, as to use the least repetitions for its creation.
used letters need to be already present in barcode
*/
/*
Vorgehen
Ex: ??bg ?v??
1. bvbg
Ex: o??v ???y
1. ovyvo
*/
std::pair<std::string, int> fill_barcode(std::string line){
    std::string barcode = "";
    if (is_incomplete_barcode(line)) {
        std::string present_chars = get_present_chars(line);
        if (present_chars.size() == 0){ // if there arent any chars alr present.
            for (int i=0; i<line.size(); i++){
                barcode += 'r';
            }
        }else if (present_chars.size() == 1){ // if there is only one char alr present.
            for (int i=0; i<line.size(); i++){
                barcode += present_chars;
            }
        }else { // if we actually have to do work fml.
            barcode = im_deeply_uncreative(line);
        }
        // insert most used char or something (maybe try that and then try other ideas until the output of 'get_barcode_pattern(barcode)' is the smallest)
        return std::make_pair(barcode, get_barcode_pattern(barcode).size());
    }
    return std::make_pair(line, get_barcode_pattern(line).size());
}

int part_01(){
    std::vector<std::string> lines = get_lines("input_test.txt"); // sum sollte = 16 sein (3 + 2 + 5 + 4 + 1 + 1)
    int required_instructions = 0;

    for (std::string l : lines){
        std::pair<std::string, int> barcode_pair = fill_barcode(l);
        std::string barcode = barcode_pair.first;    
        int barcode_instructions = barcode_pair.second;
        required_instructions += barcode_instructions;

        printf("original: '%s', filled: %s, instructions: %i\n\n", l.c_str(), barcode.c_str(), barcode_instructions);
    }
    return required_instructions;
}

int main() {
    printf("Part_01: Total required instructions: %i\n", part_01());
    return 0;
}