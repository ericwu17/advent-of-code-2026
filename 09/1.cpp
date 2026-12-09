#include <cassert>
#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>

using namespace std;

struct Square {
    int8_t borders[4];     // up (0), right (1), down (2), left (3)
};

void set_map_connections(vector<vector<Square>> & map, int i, int j, Square s) {
    int N = map.size();
    for (int k = 0; k < 4; k++) {
        map[i][j] = s;
    }
    // up
    if (s.borders[0] == 1 || s.borders[0] == 0) {
        if (i - 1 >= 0) {
            map[i-1][j].borders[2] = s.borders[0];
        }
    }
    // right
    if (s.borders[1] == 1 || s.borders[1] == 0) {
        if (j+1 < N) {
            map[i][j+1].borders[3] = s.borders[1];
        }
    }
    // down
    if (s.borders[2] == 1 || s.borders[2] == 0) {
        if (i+1 < N) {
            map[i+1][j].borders[0] = s.borders[2];
        }
    }
    // left
    if (s.borders[3] == 1 || s.borders[3] == 0) {
        if (j-1 >= 0) {
            map[i][j-1].borders[1] = s.borders[3];
        }
    }
    
}

void if_know_not_connects_set_connects(vector<vector<Square>> & map, int i, int j) {
    int num_not_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_not_connects += map[i][j].borders[k] == 0? 1 : 0;
    }
    if (num_not_connects == 2) {
        for (int k = 0; k < 4; k++) {
            bool changed = false;
            if (map[i][j].borders[k] == -1) {
                map[i][j].borders[k] = 1;
                changed = true;
            }
            if (changed) {
                cout << "found " << i << " " << j << endl;
                set_map_connections(map, i, j, map[i][j]);
            }
        }
    }
}

void if_know_connects_set_not_connects(vector<vector<Square>> & map, int i, int j) {
    int num_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
    }
    if (num_connects == 2) {
        for (int k = 0; k < 4; k++) {
            bool changed = false;
            if (map[i][j].borders[k] == -1) {
                map[i][j].borders[k] = 0;
                changed = true;
            }
            if (changed) {
                cout << "found " << i << " " << j << endl;
                set_map_connections(map, i, j, map[i][j]);
            }
        }
    }
}

long print_char(vector<vector<Square>> & map, int i, int j) {
    int num_connects = 0;
    int num_not_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
        num_not_connects += map[i][j].borders[k] == 0 ? 1 : 0;
    }
    assert(num_connects <= 2);
    if (num_not_connects == 4) {
        cout << '#';
        return 0;
    }


    if (num_connects == 2 && num_not_connects == 2) {
        long factor = 1 + (i) + (j)*1000;
        if (map[i][j].borders[0] == 1 && map[i][j].borders[1] == 1) {
            cout << 'L';
            return factor * 11;
        }
        if (map[i][j].borders[0] == 1 && map[i][j].borders[2] == 1) {
            cout << '|';
            return factor * 2;
        }
        if (map[i][j].borders[0] == 1 && map[i][j].borders[3] == 1) {
            cout << 'J';
            return factor * 13;
        }
        if (map[i][j].borders[1] == 1 && map[i][j].borders[2] == 1) {
            cout << 'F';
            return factor * 5;
        }
        if (map[i][j].borders[1] == 1 && map[i][j].borders[3] == 1) {
            cout << '-';
            return factor * 3;
        }
        if (map[i][j].borders[2] == 1 && map[i][j].borders[3] == 1) {
            cout << '7';
            return factor * 7;
        }
        throw std::logic_error("error here in print_char");
    }

    cout << '.';
    return 0;
}

void print_map(vector<vector<Square>> & map) {
    long time = 0;
    int N = map.size();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            time += print_char(map, i, j);
        }
        cout << endl;
    }

    cout<<"total time is " << time << endl;
    
}



int main() {
    std::string line;
    vector<string> lines;
    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }
    int N = lines.size();

    vector<vector<Square>> map;

    for (int i = 0; i < lines.size(); i++) {
        vector<Square> v;
        for (int j = 0; j < lines[i].size(); j++) {
            Square s = {{-1,-1,-1,-1}};
            v.push_back(s);
        }
        map.push_back(v);
    }
    // set boundaries to zero!
    for (int j = 0; j < N; j++) {
        map[0][j].borders[0] = 0;
        map[N-1][j].borders[2] = 0;
    }
    for (int i = 0; i < N; i++) {
        map[i][0].borders[3] = 0;
        map[i][N-1].borders[1] = 0;
    }

    for (int i = 0; i < lines.size(); i++) {
        for (int j = 0; j < lines[i].size(); j++) {
            switch (lines[i][j]) {
                case '.':
                    continue;
                    break;
                case '|':
                    set_map_connections(map, i, j, Square{1,0,1,0});
                    break;
                case '-':
                    set_map_connections(map, i, j, Square{0, 1, 0, 1});
                    break;
                case 'F':
                    set_map_connections(map, i, j, Square{0,1,1,0});
                    break;
                case '7':
                    set_map_connections(map, i, j, Square{0,0,1,1});
                    break;
                case 'L':
                    set_map_connections(map, i, j, Square{1,1,0,0});
                    break;
                case 'J':
                    set_map_connections(map, i, j, Square{1,0,0,1});
                    break;
                case '#': 
                    set_map_connections(map, i, j, Square{0, 0, 0, 0});
                    break;
                default: 
                    throw runtime_error("invalid character");
                    break;
            }
        }
    }

    for (int throw_away = 0; throw_away < 140*140; throw_away ++) {
        for (int i = 0; i < N; i++) {
            for (int j = 0; j < N; j++) {
                if_know_connects_set_not_connects(map, i, j);
                if_know_not_connects_set_connects(map, i, j);
            }
        }
    }

    print_map(map);
}