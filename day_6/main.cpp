#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>
#include <format>
#include <sstream>

/*
Objective: find the id, of the light in the middle (six / 6).
                    4--9--2
                    |  |  |
                    1--6--5
                    |  |  |
                    3--8--7
*/

// to-do: move connections over to classes, because oop

std::vector<std::string> get_lines(const std::string& file_name){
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

struct light{
    int id;
    std::vector<int> neighbors;
    int greates_distance_to_other_light;
};

std::vector<light> get_lights(const std::vector<std::string> lines){
    std::vector<light> lights;
    
    for (std::string line : lines){
        light l;
        std::vector<int> neighbors;

        int origin = std::stoi(line.substr(0,line.find('-')));
        
        std::stringstream ss(line.substr(line.find('-')+1, line.length()-1));
        std::string token;
        while(getline(ss, token, ',')){
            int destination = std::stoi(token);
            neighbors.push_back(destination);
        }
        
        l.id = origin;
        l.neighbors = neighbors;
        lights.push_back(l);
    }

    // findet wirklich *alle* nachbarn
    for(light& l : lights){
        for (const light otherLight : lights){
            if (l.id == otherLight.id)continue;

            for (int neighbor : otherLight.neighbors){
                if (neighbor == l.id){
                    // vermeided duplikate (hässlig ik)
                    bool already_pushed = false;
                    for (int existingNeighbor : l.neighbors){
                        if (existingNeighbor == otherLight.id){
                            already_pushed = true;
                        }
                    }
                    if (!already_pushed){
                        l.neighbors.push_back(otherLight.id);
                    }
                }
            }
        }
    }

    return lights;
}

std::unordered_map<int, int> get_distances_from(const light& start, const std::vector<light>& lights) {
    std::unordered_map<int, int> distances;
    std::vector<int> to_visit = {start.id};

    distances[start.id] = 0;

    for (std::size_t i = 0; i < to_visit.size(); ++i) {
        int current_id = to_visit[i];

        for (const light& l : lights) {
            if (l.id != current_id) continue;

            for (int neighbor : l.neighbors) {
                if (distances.find(neighbor) != distances.end()) continue;

                distances[neighbor] = distances[current_id] + 1;
                to_visit.push_back(neighbor);
            }
            break;
        }
    }

    return distances;
}


// Theorie: das Licht in der Mitte müsste jeweils den kurz möglichsten Pfad zu jedem anderen Licht besitzen.
light get_center_light(const std::vector<light>& lights){
    std::vector<std::pair<const light*, int>> furthest_distances_per_lights;

    for (const light& l : lights) {
        auto distances = get_distances_from(l, lights);
        std::pair<const light*, int> furthest_distance_per_light{&l, 0};

        for (const light& otherLight : lights) {
            auto it = distances.find(otherLight.id);
            int distance = (it == distances.end()) ? INT32_MAX : it->second;

            if (distance > furthest_distance_per_light.second) {
                furthest_distance_per_light.second = distance;
            }
        }

        furthest_distances_per_lights.push_back(furthest_distance_per_light);
    }

    std::pair<const light*, int> shortest_distance_pair(0,INT32_MAX);

    for (const auto& entry : furthest_distances_per_lights) {
        const light& item = *entry.first;
        int distance = entry.second;

        if (distance < shortest_distance_pair.second){
            shortest_distance_pair = entry;
        }
    }

    return *shortest_distance_pair.first;
}

void part01(){
    std::vector<std::string> lines = get_lines("input_part01.txt");
    
    std::vector<light> lights = get_lights(lines);

    light a;
    light b;
    for(int i=0; i<lights.size(); i++){
        if (i==0){
            a = lights[i];
        }else if(i == 4){
            b = lights[i];
        }
    }

    for(light& l : lights){
        printf("ID: %i\n", l.id);
        printf("Direct Neighbor:");
        for (int neighbor : l.neighbors){
            printf("%i ", neighbor);
        }
        printf("; Size: %i", l.neighbors.size());
        printf("\n");
        printf("\n\n");
    }

    printf("Center light: %i\n", get_center_light(lights).id);
}

int main() {
    printf("Part 01: \n");
    part01();
    printf("Part 02: \n");
    return 0;
}