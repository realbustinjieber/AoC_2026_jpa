#include <cstdio>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <format>
#include <cstdlib>

/*
Objective: count all squares that are formed by 4 trees on each map.
Tree: '#', Ground: '.'
Dimensions: 141 x 141 chars
How is a square defined?: 
    1. (line a) is the current char a '#' ? (store the position in char arr)
    2. (line a) is the current char a '#' ? (store the position in char arr)
    3. calculate distance D between both '#' in line a
    4. is there a '#' at the position of the first '#' in line XYZ (xyz = distance D)
    5. is there a '#' in the same line, but +D offsets from the other?
    => RECTANGLE!!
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

struct TreePos{
    int x1,x2;
};

void part_01(){
    std::vector<std::string> lines = get_lines("input_part01.txt");
    int rectangle_count = 0;
    
    for (int i=0; i<lines.size(); i++) {
        std::vector<char> line_a(lines[i].begin(), lines[i].end());

        for (int j=0; j<line_a.size(); j++) {
            TreePos treePos = {0,0};
            if (line_a[j] == '#'){ // upper left
                treePos.x1 = j;
                for (int g=j+1; g<line_a.size(); g++) {
                    if (line_a[g] == '#'){ // upper right
                        treePos.x2 = g;

                        int distance_x1_to_x2 = treePos.x2 - treePos.x1;
                        int line_b_pos = i + distance_x1_to_x2;
                        
                        if(line_b_pos >= lines.size()){continue;}
                        std::vector<char> line_b(lines[line_b_pos].begin(), lines[line_b_pos].end());
                        
                        if (line_b[treePos.x1] == '#' && line_b[treePos.x2] == '#'){ // bottom left & right
                                printf("found rectangle at: x1: %i:%i, x2: %i:%i, y1: %i:%i, y2: %i:%i \n",
                                    i,treePos.x1, i,treePos.x2, line_b_pos, treePos.x1, line_b_pos, treePos.x2); // ugly ass debug print
                                
                                rectangle_count++;
                        }
                    }
                }
            }
        }
    }
    printf("\nrectangles found: %i\n", rectangle_count);
}

/*
CURRENT ISSUE: counts rectangles twice! once normally and once backward (ground up)
*/

struct rectangle {
    int a,b,c,d;
};

bool rect_already_found(rectangle r, std::vector<rectangle> rectangles) {
    for (rectangle old_r : rectangles){
        if(r.a == old_r.a && 
            r.b == old_r.b && 
            r.c == old_r.c && 
            r.d == old_r.d) {
            return true;
        }
    }
    return false;
}

// stuck, because i cant seem to identify why my rectangles are counted twice (sometimes) and sometimes not counted at all.. new if-function didnt help...
void part_02() {
    std::vector<std::string> lines = get_lines("input_test.txt");
    std::vector<rectangle> rectangles;
    
    for (int i=0; i<lines.size(); i++) {
        std::vector<char> line_a(lines[i].begin(), lines[i].end());

        for (int j=0; j<line_a.size(); j++){
            if (line_a[j] == '#'){ // upper-left
                //printf("(%i) j: # at %i\n", i, j);

                for (int h=0; h<lines.size(); h++) { // alle anderen lines durchgucken
                    std::vector<char> line_b(lines[h].begin(), lines[h].end());

                    for (int g=j+1; g<line_b.size(); g++){
                        if(line_b[g] == '#') { // upper-right
                            //printf("    (%i) g: # at %i\n", h, g);

                            int x_distance = g-j;
                            int y_distance = h-i;

                            //printf("        x_dist %i ; y_dist: %i \n", x_distance, y_distance);

                            // if rect is rotated to the right: + y_dist
                            // if rotateted towards the left: - y_dist
                            // both options should be explored!

                            int line_pos_c = i+x_distance; // bottom left
                            int line_pos_d = h+x_distance; // bottom right
                            if(line_pos_c < 0 || line_pos_d < 0 || line_pos_c >= lines.size() || line_pos_d >= lines.size()){continue;} // skips invalid lines (ex: -1, 6 etc in a 5x5 grid)

                            int x_pos_c = j-y_distance;
                            int x_pos_d = g-y_distance;
                            if(x_pos_c < 0 || x_pos_d < 0 || x_pos_c >= lines[line_pos_c].size() || x_pos_d >= lines[line_pos_d].size()){continue;}
                            //printf("         x_c: %i, x_y: %i\n", x_pos_c, x_pos_d);


                            if (lines[line_pos_c][x_pos_c] == '#' && lines[line_pos_d][x_pos_d] == '#'){
                                int a = j;
                                int b = g;
                                int c = x_pos_c;
                                int d = x_pos_d;
                                rectangle rect = {a,b,c,d};
                                if(!rect_already_found(rect, rectangles)) {
                                    rectangles.push_back(rect);
                                    printf("RECT! at %i:%i, %i:%i, %i:%i, %i:%i \n", i, j, h, g, line_pos_c, x_pos_c, line_pos_d, x_pos_d);
                                }

                            }
                        }
                    }
                }

            }
        }
    }
    printf("\nrectangles found: %i\n", rectangles.size());
}

int main() {
    //part_01();
    part_02();
    return 0;
}