#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>


bool can_be_solved(std::string const& line, int num) {
    std::unordered_map<int, char> m;
    for (int i = 0; i < line.size(); i++) {
        if (line[i] == '?') {
            continue;
        }

        int modded = i % num;
        if (!m.contains(modded)) {
            m[modded] = line[i];
        } else {
            if (m[modded] != line[i]) {
                return false;
            }
        }
    }

    return true;
}

int get_total(std::string const& line) {
    if (line.size() <= 1) {
        return 1;
    }
    for (int i = 1; i <= line.size(); i++) {
        if (can_be_solved(line, i)) {
            std::cout << line <<  " : " << i << std::endl;
            return i;
        }
    }
    return -1;
    throw std::logic_error("logic err");
}


int main() {
    int total = 0;
    std::string line;
    std::string actual_line;
    while (std::getline(std::cin, line)) {
        for (char c : line) {
            actual_line.push_back(c);
        }
    }
    get_total(actual_line);

    // std::cout << "total is " << total << std::endl;


}