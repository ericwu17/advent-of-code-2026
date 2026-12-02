#include <iostream>
#include <fstream>
#include <string>
#include <stdexcept>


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
        int curr_pos = 0;
        int total_distance = 0;

        for (char c : s) {
            int next_pos = char_to_int(c);
            int d = ((next_pos + 6) - curr_pos) % 6;
            if (d == 0) {
                d = 6;
            }
            curr_pos = next_pos;
            total_distance += d;
        }

        std::cout << "total distance is " << total_distance << std::endl;

    }
}