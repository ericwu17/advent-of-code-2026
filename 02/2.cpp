#include <iostream>
#include <string>
#include <unordered_map>
#include <stdexcept>
#include <vector>


int char_to_int(char c) {
    switch (c) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default: throw std::runtime_error("invalid char to int");
    }
}

int main() {
    std::string s;
    while (std::getline(std::cin, s)) {
        // std::cout << s << std::endl;

        std::unordered_map<int, int>m;

        for (char c : s) {
            m[char_to_int(c)] ++;
        }

        std::string rearranged;

        std::vector<char> chars = {'r', 'v', 'b', 'g', 'y', 'o'};
        
        for (int i = 0; i < 6; i++) {
            char c = chars[i];
            int count = m[char_to_int(c)];
            for (int j = 0; j < count; j++) {
                rearranged.push_back(c);
            }
        }
        std::cout << "rearranged is " << rearranged << std::endl;

        int curr_pos = 0;
        int total_distance = 0;

        for (char c : rearranged) {
            int next_pos = char_to_int(c);
            int d = ((next_pos + 6) - curr_pos) % 6;
            if (d == 0) {
                d = 6;
            }
            curr_pos = next_pos;
            total_distance += d;
        }

        std::cout << "total distance after rearrangement is " << total_distance << std::endl;



    }
}