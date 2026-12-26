#include <cstddef>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <format>

/*
--- Day 7: Lava Flows ---
Extract the coordinates of the SHOVEL, through the "riddle" / emergency-plan.
*/

std::vector<std::string> get_lines(const std::string& file_name){
    std::ifstream file(file_name);
    std::vector<std::string> lines;
    std::string line;

    if (file.is_open()){
        while (std::getline(file, line)) {
            lines.push_back(line);
        }
    }else{
        const std::string err_msg = std::format("The file '{}' is missing!", file_name);
        throw std::runtime_error(err_msg);
    }
    return lines;
}

struct location {
    std::string id;
    int x;
    int y;
};

void part_01(){
    const std::vector<std::string> lines = get_lines("input_part02.txt");
    
    std::vector<location> locations;

    bool done = false;
    int max_tries = lines.size();
    int tries = 0;

    while(!done && tries++ <= max_tries){
        done = true;
        for (const std::string& l : lines){
            location loc;

            size_t is_pos = l.find(" is ");
            loc.id = l.substr(0, is_pos);

            // skipps the current line if it is already in locations
            bool already_known = false;
            for (const location& existing : locations) {
                if (existing.id == loc.id) {
                    already_known = true;
                    break;
                }
            }
            if (already_known) continue;

            if (l.find("from") != std::string::npos){ // only selects relative pos with abs. numbers.
                // Example: 'B is +17,-161 from A'
                size_t from_pos = l.find(" from ");

                std::string relative_loc_id = l.substr(from_pos+6);

                for (location relative_loc : locations){
                    if (relative_loc.id == relative_loc_id){
                        
                        // ugly asf, but i cant be bothered atp
                        std::string x_offset_str = l.substr(l.find("is")+3, l.find(',')-(l.find("is")+3));
                        std::string y_offset_str = l.substr(l.find(',')+1, (l.find("from")-1)-(l.find(',')+1));
                    
                        loc.x = relative_loc.x + std::stoi(x_offset_str);
                        loc.y = relative_loc.y + std::stoi(y_offset_str);

                        printf("%s is at %i, %i\n", loc.id.c_str(), loc.x, loc.y);

                        locations.push_back(loc);
                    }
                }
                done = false;   
            }else if (l.find("between") != std::string::npos){ // only selects relative pos between two known others.
                // Example: 'SHOVEL is between F and C'
                size_t and_pos = l.find(" and ");
                size_t between_pos = l.find(" between ");

                std::string loc_id_a = l.substr(between_pos+9, and_pos-(between_pos+9));
                std::string loc_id_b = l.substr(and_pos+5);

                // again ugly asf, but even the ai didnt find anything cooler (i didnt even try tbh)
                int a_x = 0, a_y = 0, b_x = 0, b_y = 0;
                bool found_a = false, found_b = false;
                for (const location& existing : locations) {
                    if (existing.id == loc_id_a){
                        a_x = existing.x;
                        a_y = existing.y;
                        found_a = true;
                    }else if (existing.id == loc_id_b){
                        b_x = existing.x;
                        b_y = existing.y;
                        found_b = true;
                    }
                }
                
                if (!found_a || !found_b) continue;
                loc.x = (a_x + b_x) / 2;
                loc.y = (a_y + b_y) / 2;
                
                printf("%s is at %i, %i\n", loc.id.c_str(), loc.x, loc.y);

                locations.push_back(loc);
                done = false;   
            }else { // fills locations with already known positions
                std::string x_str = l.substr(l.find("at")+3, l.find(',') - (l.find("at")+3));
                std::string y_str = l.substr(l.find(',')+1, l.length());
                loc.x = std::stoi(x_str);
                loc.y = std::stoi(y_str);

                printf("%s is at %i,%i\n", loc.id.c_str(), loc.x, loc.y);
                
                locations.push_back(loc);
                done = false;   
            }
        }
    }
}

int main(){
    printf("Part 01: \n");
    part_01();
    return 0;
}