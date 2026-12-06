#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>

using namespace std;



void parse_line(std::string line, std::unordered_map<int, std::vector<int>>& connections) {
    std::string key;
    std::vector<int> vals;
    int i;
    while (i < line.size()) {
        if (line[i] == '-') {
            i++;
            break;
        } else {
            key += line[i];
        }
        i++;
    }
    int key_int = stoi(key);
    std::string val;
    while (i < line.size()) {
        if (line[i] == ',') {
            int v = stoi(val);
            vals.push_back(v);
            val = std::string("");
        } else {
            val += line[i];
        }
        i++;
    }
    int v = stoi(val);
    vals.push_back(v);
    val = std::string("");
    

    connections[key_int] = vals;
}

void add_conn(int a, int b, std::unordered_map<int, std::vector<int>>& connections) {
    bool contained = false;
    for (int v : connections[a]) {
        if (v == b) {
            contained = true;
        }
    }
    if (!contained) {
        connections[a].push_back(b);
    }
}

void print_map(vector<vector<optional<int>>> const& map) {
    // for (int i = 0; i < map.size(); i++) {
    //     for (int j = 0; j < map[i].size(); j++) {
    //         if (map[i][j].has_value()) {
    //             std::cout << map[i][j].value() << " ";
    //         } else {
    //             std::cout << "_" << " ";
    //         }
    //     }
    //     std::cout << std::endl;
    // }

    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (*map[i][j] == 1 || *map[i][j] == 2 || *map[i][j] == 3) {
                std::cout << map[i][j].value() << " is at " << i << ", " << j << std::endl;;
            }
        }
        // std::cout << std::endl;
    }
}

bool is_val(vector<vector<optional<int>>> const& map, int i, int j, int v) {
    if (i < 0 || i >= map.size()) {
        return false;
    }
    if (j < 0 || j >= map[i].size()) {
        return false;
    }
    return (map[i][j].has_value() && map[i][j].value() == v);
}

bool is_connected(vector<vector<optional<int>>> const& map, int i, int j, int v) {
    if (is_val(map, i + 1, j, v)) {
        return true;
    }
    if (is_val(map, i - 1, j, v)) {
        return true;
    }
    if (is_val(map, i, j+1, v)) {
        return true;
    }
    if (is_val(map, i, j-1, v)) {
        return true;
    }
    return false;
}

void flip_ho(vector<vector<optional<int>>> & map) {
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size()/2; j++) {
            optional<int> t = map[i][j];
            map[i][j] = map[i][map.size() - j];
            map[i][map.size() - j] = t;
        }
    }
}

void flip_diag(vector<vector<optional<int>>> & map) {
    for (int i = 0; i < map.size(); i++) {
        for (int j = i+1; j < map[i].size(); j++) {
            optional<int> t = map[i][j];
            map[i][j] = map[j][i];
            map[j][i];
        }
    }
}

bool is_correct_orientation(vector<vector<optional<int>>>const & map) {
    int I = 0;
    int J = 0;
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (*map[i][j] == 1 ) {
                I = i;
                J = j;
                break;
            }
        }
    }
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (*map[i][j] == 2) {
                if (i - I != 29-47 || j - J != 59-30) {
                    return false;
                }
            } if (*map[i][j] == 3) {
                if (i - I != 56-47 || j - J != 35-30) {
                    return false;
                }
            }
        }
    }
    for (int i = 0; i < map.size(); i++) {
        for (int j = 0; j < map[i].size(); j++) {
            if (*map[i][j] == 2026) {
                int found_i = 47 + i - I;
                int found_j = 30 + j - J;
                cout << "coordinates are " << found_i << " " << found_j << std::endl;
            } 
        }
    }
    return true;

}

int main() {
   int total = 0;
    std::string line;

    std::unordered_map<int, std::vector<int>> connections_draft;

    while (std::getline(std::cin, line)) {
        parse_line(line, connections_draft);
    }
    std::unordered_map<int, std::vector<int>> connections;

    for (auto const& [k, v] : connections_draft) {
        for (auto vv : v) {
            add_conn(k, vv, connections);
            add_conn(vv, k, connections);
        }
    }

    // PRINT THE CONNECTIONS LIST
    // for (auto const& [k, v] : connections) {
    //     std::cout << k << " is connected to ";
    //     for (auto vv : v) {
    //         std::cout << vv << ", ";
    //     }
    //     std::cout << std::endl;
    // }


    int N = std::sqrt(connections.size());

    vector<vector<optional<int>>> map;

    for (int i = 0; i < N; i++) {
        vector<optional<int>> v;
        for (int j = 0; j < N; j++) {
            v.push_back(nullopt);
        }
        map.push_back(v);
    }

    // Seed the map on the top left with something connected to 2 things
    for (auto const& [k, v] : connections) {
        if (v.size() == 2) {
            map[0][0] = k;
            break;
        }
    }

    // fill in the top border
    for (int i = 1; i < N; i++) {
        // fill in map[0][i];
        for (int v : connections[map[0][i-1].value()]) {
            if (!is_connected(map, 0, i-1, v) && connections[v].size() <= 3) {
                map[0][i] = v;
                break;
            }
        }
    }

    for (int i = 1; i < N; i++) {
        for (int j = 0; j < N; j++) {
            for (int v : connections[map[i-1][j].value()]) {
                if (!is_connected(map, i-1, j, v)) {
                    map[i][j] = v;
                    break;
                }
            }
        }
    }

    while (1) {
        if (is_correct_orientation(map)) {
            break;
        }
        flip_ho(map);
        if (is_correct_orientation(map)) {
            break;
        }
        flip_diag(map);
    }

    std::cout << "found a correct orientation" << std::endl;
    print_map(map);

    // std::cout << "size of map is " << connections.size() << " " << N << std::endl;

    // std::cout << "answer is " << map[N/2][N/2].value() << std::endl;
}