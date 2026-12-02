#include <iostream>
#include <fstream>
#include <ostream>
#include <string>
#include <vector>

std::vector<char> get_chars(std::string file_name){
    std::ifstream file(file_name);
    std::vector<char> chars;
    
    char c;
    if (file.is_open()){
        while (file.get(c)) {
            if(c != '\n' && c != '\r'){
                chars.push_back(c);
            }
        }
    }
    return chars;
}

std::vector<char> get_map(long waypoint_size){
    std::vector<char> chars;
    std::string pattern = "roygbv";
    for(int i=0; i<waypoint_size*10; i++){
        for(char c : pattern){
            chars.push_back(c);
        }
    }
    return chars;
}

void part_01(){
    char instruction = 'r'; // starting-waypoint (red)
    int position_on_map = 1;

    std::vector<char> waypoints = get_chars("input.txt");
    std::vector<char> map = get_map(waypoints.size());

    for(int i=0; i<waypoints.size(); i++){
        char curr_waypoint = waypoints[i];
        std::cout << "w: " << curr_waypoint << std::endl;

        for(int j=position_on_map+1; j<map.size(); j++){
            char curr_map_char = map[j];
            std::cout << "m: " << curr_map_char << std::endl;
            
            if(curr_map_char == instruction){
                std::cout << "match: " << curr_map_char << ":" << instruction << std::endl;
                std::cout << "curr pos: " << j << std::endl;
                position_on_map = j;
                break;
            }
        }
        if(i+1<waypoints.size()){
            char next_waypoint = waypoints[i+1];
            instruction = next_waypoint;
        }
    }

    std::cout << "last char: " << instruction << std::endl;
    std::cout << "position_on_map: " << position_on_map << std::endl;
}

void part_02(){
    
}

int main() {

    part_01();

    return 0;
}