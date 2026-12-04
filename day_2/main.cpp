#include <cstdio>
#include <iostream>
#include <fstream>
#include <ostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <format>

std::vector<char> get_waypoints(std::string file_name){
    std::ifstream file(file_name);
    std::vector<char> chars;
    
    char c;
    if (file.is_open()){
        while (file.get(c)) {
            if(c != '\n' && c != '\r'){
                chars.push_back(c);
            }
        }
    }else{
        std::string err_msg = std::format("The file '{}' is missing!", file_name);
        throw std::runtime_error(err_msg);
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

long get_distance_traveled(std::vector<char> waypoints, std::vector<char> map) {
    int position_on_map = 1;

    for(int i=0; i<waypoints.size(); i++){
        char curr_waypoint = waypoints[i];
        std::cout << "w: " << curr_waypoint << std::endl;

        for(int j=position_on_map+1; j<map.size(); j++){
            char curr_map_char = map[j];
            std::cout << "m: " << curr_map_char << std::endl;
            
            if(curr_map_char == curr_waypoint){
                std::cout << "match: " << curr_map_char << ":" << curr_waypoint << std::endl;
                std::cout << "curr pos: " << j << std::endl;
                position_on_map = j;
                break;
            }
        }
    }

    return position_on_map;
}

void part_01(){
    std::vector<char> waypoints_part01 = get_waypoints("input_part01.txt");
    get_distance_traveled(
        waypoints_part01, 
        get_map(waypoints_part01.size())
    );
}

// ugly asf dont @ me
int lookup_char_distances(char a){
    // "roygbv"
    switch (a) {
        case 'r':
            return 6;
            break;
        case 'v':
            return 5;
            break;
        case 'b':
            return 4;
            break;
        case 'g':
            return 3;
            break;
        case 'y':
            return 2;
            break;
        case 'o':
            return 1;
            break;
        default: // i wouldnt know why this arm should be executed at all, im just satisfying the compiler oh lord!
            return 0;
            break;
    }
}

void part_02(){
    std::vector<char> waypoints = get_waypoints("input_part02.txt");
    std::vector<char> map = get_map(waypoints.size());

    // organize waypoints for furthest possible distance (selection sort)
    for (int i=0; i<waypoints.size()-1; i++) {
        int max_index = i;

        for (int j=i+1; j < waypoints.size(); j++){
            if (lookup_char_distances(waypoints[max_index]) < lookup_char_distances(waypoints[j])){
                max_index = j;
            }
        }
        std::swap(waypoints[i], waypoints[max_index]);
    }

    std::cout << waypoints.data() << std::endl;

    get_distance_traveled(waypoints, map);
}

int main() {

    // Part 1
    //part_01();
    // Part 2
    part_02();

    return 0;
}