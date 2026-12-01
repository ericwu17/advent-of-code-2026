#include <iostream>
#include <fstream>
#include <string>
#include <unordered_map>
#include <algorithm>
#include <vector>


struct Tup {
    int count;
    int val;

    auto operator<=>(const Tup& other) const = default;
};

int main() {
    std::ifstream f("in.txt");
    if (!f.is_open()) {
        std::cout << "error opening file" << std::endl;
        exit(1);
    }

    std::string s;

    std::unordered_map<int, int> m;

    while(std::getline(f, s)) {
        int i = stoi(s);
        m[i] ++;
    }

    std::vector<Tup> tups;
    for (auto & [k, v] : m) {
        tups.push_back({v, k});
    }

    std::sort(tups.begin(), tups.end());
    // std::reverse(tups.begin(), tups.end());

    for (auto t : tups) {
        std::cout << "id " << t.val << " count: " << t.count << std::endl;
    }
}

