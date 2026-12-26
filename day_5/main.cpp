#include <algorithm>
#include <exception>
#include <queue>
#include <vector>
#include <format>
#include <cstdio>
#include <fstream>
#include <sstream>
#include <iostream>
#include <string>
#include <stdexcept>

/*
Objective: find the highest value archivable through three of the given inputs
*/

std::vector<std::string> get_lines(std::string file_name){
    std::ifstream file(file_name);
    std::vector<std::string> lines;
    std::string line;

    if (file.is_open()){
        while (std::getline(file, line)) {
            std::stringstream sstream(line);
            std::string word;

            while (std::getline(sstream, word, ']')){
                word.erase(0,word.find_first_not_of(' ')); // removes the whitespaces
                word.erase(0,1); // removes the leading '['
                lines.push_back(word);
            }
        }
    }else{
        std::string err_msg = std::format("The file '{}' is missing!", file_name);
        throw std::runtime_error(err_msg);
    }
    return lines;
}

int convert_to_octet(int n){
    std::string octet = "";
    while (n != 0){
        octet += std::to_string(n%8);
        n = (int)(n/8);
    }
    std::reverse(octet.begin(), octet.end());
    return std::stoi(octet);
}

int execute_instruction(std::string instruction, int value) {
    if (instruction.find("->") != std::string::npos){ // alle vorkommen von A mit B tauschen [A->B]
        char num_1 = instruction[0];
        char num_2 = instruction[instruction.size()-1];
        std::string value_str = std::to_string(value);
        
        std::replace(value_str.begin(), value_str.end(), num_1, num_2);
        value = std::stoi(value_str);
    }else if(instruction[0] == '/'){
        int num = std::stoi(instruction.substr(1,1));
        value /= num;
    }else if(instruction[0] == '*'){
        int num = std::stoi(instruction.substr(1,1));
        value *= num;
    }else if(instruction == "oct"){ // in octet darstellung umwandeln
        if (value == 0) return 0;
        value = convert_to_octet(value);
    }else if(instruction == "bksp"){ //rechtes digit löschen
        std::string value_str = std::to_string(value);
        if (value_str.size() > 1) value_str.pop_back();
        value = std::stoi(value_str);
    }else{ // Fall [A] - A and die value anhängen
        int num = std::stoi(instruction.substr(0,1));
        value = value*10 + num;
    }
    return value;
}

int get_3x_combination_sum(std::vector<std::string> instructions, int value){
    std::vector<std::string> combinations;
    std::vector<int> sum_list;
    
    for (int i=0; i<instructions.size(); i++){
        for (int j=0; j<instructions.size(); j++){
            for (int k=0; k<instructions.size(); k++){
                
                try {
                    int current_instruction_value = execute_instruction(instructions[i], value);
                    current_instruction_value = execute_instruction(instructions[j], current_instruction_value);
                    current_instruction_value = execute_instruction(instructions[k], current_instruction_value);
                    
                    bool alr_exists = false;
                    for (int i : sum_list) {
                        if (i == current_instruction_value) alr_exists=true;
                    }
                    if (!alr_exists) sum_list.push_back(current_instruction_value);
                    
                    combinations.push_back(instructions[i]); 
                    combinations.push_back(instructions[j]);
                    combinations.push_back(instructions[k]);
                } catch (const std::exception& e) {
                        std::cerr << "Kombination fehlgeschlagen: "
                                    << instructions[i] << ", "
                                    << instructions[j] << ", "
                                    << instructions[k] << " — "
                                    << e.what() << '\n';
                }
            }
        }
    }
    int sum = 0;
    for (int i : sum_list) {
        sum += i;
    }
    return sum;
}

// get sum of all combinations; a combination is invalid, if it pushes the sum over 4 digits.
int get_all_combination_sum(const std::vector<std::string>& instructions){
    constexpr int MAX_VALUE = 9999;
    
    std::queue<int> queue;
    std::vector<bool> val_created(MAX_VALUE+1, false); // n=value of the currently ran executions, value=if this value should be used 

    queue.push(0);
    val_created[0] = true;
    
    while (!queue.empty()){
        int current = queue.front();
        queue.pop();

        for (const std::string& instruction : instructions){
            int new_value = 0;
            try { // needs to be this way, because of my horrible exception handling in 'execute_instruction()'.
                new_value = execute_instruction(instruction, current);
            } catch (const std::exception& e) {
                continue;
            }

            if (new_value > MAX_VALUE || new_value < 0)continue; // skips values >9999.

            // checks wether the value was already created, and sets the value accordingly (also pushes the new value back onto the queue)
            if (!val_created[new_value]){
                queue.push(new_value);
                val_created[new_value] = true;
            }
        }
    }
    
    int sum=0;

    for (int value=0; value<=MAX_VALUE; value++){
        if (val_created[value]){
            sum += value;
        }
    }

    return sum;
}

/*
alle kombination aus 3 button presses basteln
*/
int part01(){
    std::vector<std::string> instructions = get_lines("input_part01.txt");

    return get_3x_combination_sum(instructions, 0);
}

int part02(){
    std::vector<std::string> instructions = get_lines("input_part01.txt");

    return get_all_combination_sum(instructions);
}

int main(){
    printf("Part 01: %i\n", part01());
    printf("Part 02: %i\n", part02());
    return 0;
}