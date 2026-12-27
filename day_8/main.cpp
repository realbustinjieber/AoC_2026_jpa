#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>
#include <format>
#include <algorithm>

/*
Objective: generate a password from the seed, then if the seed has min. 'start+length' amount of characters return the password.
PW-Gen: 
1. do 'n'-steps while pw-length < 'start+length'
2. take 'n' characters from the 'n' pos. and append them to the password-str.
*/

constexpr bool DEBUG = true;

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

struct password_settings{
    std::string seed;
    int start;
    int length;
};

password_settings get_settings(const std::vector<std::string>& lines){
    password_settings settings;

    for (const std::string& line : lines){
        size_t seed_pos = line.find("Seed: ");
        size_t start_pos = line.find("start: ");
        size_t length_pos = line.find("length: ");

        if (seed_pos != std::string::npos){
            settings.seed = line.substr(seed_pos+6);
            if (DEBUG) printf("Seed: %s\n", settings.seed.c_str());
        
        }else if(start_pos != std::string::npos){
            settings.start = std::stoi(line.substr(start_pos+7));
            if (DEBUG) printf("Password start: %i\n", settings.start);
        
        }else if(length_pos != std::string::npos){
            settings.length = std::stoi(line.substr(length_pos+8));
            if (DEBUG) printf("Password length: %i\n", settings.length);
        }
    }
    return settings;
}

std::string get_block_slice(const int& n, const std::string& password_block){
    std::string slice = password_block.substr(n-1, n);
    std::reverse(slice.begin(), slice.end());
    return slice;
}

std::string get_password_lazy(const password_settings& settings){
    std::string password_block = settings.seed;
    int m = settings.start+settings.length;

    for (int n=1; n<m; n++){ //maybe gehts auch kürzer.
        if (password_block.length() >= m){
            if (DEBUG) printf("%s\n", password_block.c_str());
            std::string password = password_block.substr(settings.start-1, settings.length);
            return password;
        }

        password_block += get_block_slice(n, password_block);
    }
    return "";
}

std::string get_password(const password_settings& settings){
    int cur_pos = settings.start;
    return "";
}

void test(){
    const std::vector<std::string> lines = get_lines("input_test.txt");
    password_settings settings = get_settings(lines);

    printf("Password: %s\n", get_password_lazy(settings).c_str());
}

void part_01(){
    const std::vector<std::string> lines = get_lines("input_part01.txt");
    password_settings settings = get_settings(lines);
    printf("Password: %s\n", get_password_lazy(settings).c_str());
}

void part_02(){
    const std::vector<std::string> lines = get_lines("input_part01.txt");
    password_settings settings = get_settings(lines);
    settings.start += 100000000000000; // I hate AoC 
    printf("Password: %s\n", get_password(settings).c_str());
}

int main(){
    printf("Test: \n");
    test();
    printf("Part 01: \n");
    part_01();
    printf("Part 02: \n");
    part_01();
    return 0;
}