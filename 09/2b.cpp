#include <cassert>
#include <cmath>
#include <deque>
#include <iostream>
#include <ostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <fstream>

using namespace std;

struct pairhash {
public:
  template <typename T, typename U>
  std::size_t operator()(const std::pair<T, U> &x) const
  {
    return std::hash<T>()(x.first) ^ std::hash<U>()(x.second);
  }
};

struct Square {
    int8_t borders[4];     // up (0), right (1), down (2), left (3)
};



bool check_num_connects(vector<vector<Square>> const& map, int i, int j) {
    int num_not_connects = 0;
    int num_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_not_connects += map[i][j].borders[k] == 0? 1 : 0;
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
    }
    assert (num_connects != 4);
    if (num_connects == 3) {
        return false;
    }
    if (num_connects == 1 && num_not_connects == 3) {
        return false;
    }
    return true;
}

bool set_map_connections(vector<vector<Square>> & map, int i, int j, Square s) {
    int N = map.size();
    for (int k = 0; k < 4; k++) {
        map[i][j] = s;
    }
    // up
    if (s.borders[0] == 1 || s.borders[0] == 0) {
        if (i - 1 >= 0) {
            map[i-1][j].borders[2] = s.borders[0];
            if (!check_num_connects(map, i-1, j)) {
                return false;
            }
        }
    }
    // right
    if (s.borders[1] == 1 || s.borders[1] == 0) {
        if (j+1 < N) {
            map[i][j+1].borders[3] = s.borders[1];
            if (!check_num_connects(map, i, j+1)) {
                return false;
            }
        }
    }
    // down
    if (s.borders[2] == 1 || s.borders[2] == 0) {
        if (i+1 < N) {
            map[i+1][j].borders[0] = s.borders[2];
            if (!check_num_connects(map, i+1, j)) {
                return false;
            }
        }
    }
    // left
    if (s.borders[3] == 1 || s.borders[3] == 0) {
        if (j-1 >= 0) {
            map[i][j-1].borders[1] = s.borders[3];
            if (! check_num_connects(map, i, j-1)) {
                return false;
            }
        }
    }
    return true;
}

bool if_know_not_connects_set_connects(vector<vector<Square>> & map, int i, int j) {
    int num_not_connects = 0;
    int num_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_not_connects += map[i][j].borders[k] == 0? 1 : 0;
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
    }
    if (num_not_connects == 2 && num_connects < 2) {
        for (int k = 0; k < 4; k++) {
            if (map[i][j].borders[k] == -1) {
                map[i][j].borders[k] = 1;
            }
        }
        return set_map_connections(map, i, j, map[i][j]);
    }
    return false;
}

bool if_know_connects_set_not_connects(vector<vector<Square>> & map, int i, int j) {
    int num_not_connects = 0;
    int num_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_not_connects += map[i][j].borders[k] == 0? 1 : 0;
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
    }
    if (num_connects == 2 && num_not_connects < 2) {
        for (int k = 0; k < 4; k++) {
            if (map[i][j].borders[k] == -1) {
                map[i][j].borders[k] = 0;
            }
        }
        return set_map_connections(map, i, j, map[i][j]);
    }
    return false;
}

long print_char(vector<vector<Square>> const& map, int i, int j, ofstream &ofs) {
    int num_connects = 0;
    int num_not_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
        num_not_connects += map[i][j].borders[k] == 0 ? 1 : 0;
        // cerr << static_cast<int>(map[i][j].borders[k]) << " ";
    }
    // cerr << endl;
    assert(num_connects <= 2);
    if (num_not_connects == 4) {
        ofs << '#';
        return 0;
    }


    if (num_connects == 2 && num_not_connects == 2) {
        long factor = 1 + (i) + (j)*1000;
        if (map[i][j].borders[0] == 1 && map[i][j].borders[1] == 1) {
            ofs << 'L';
            return factor * 11;
        }
        if (map[i][j].borders[0] == 1 && map[i][j].borders[2] == 1) {
            ofs << '|';
            return factor * 2;
        }
        if (map[i][j].borders[0] == 1 && map[i][j].borders[3] == 1) {
            ofs << 'J';
            return factor * 13;
        }
        if (map[i][j].borders[1] == 1 && map[i][j].borders[2] == 1) {
            ofs << 'F';
            return factor * 5;
        }
        if (map[i][j].borders[1] == 1 && map[i][j].borders[3] == 1) {
            ofs << '-';
            return factor * 3;
        }
        if (map[i][j].borders[2] == 1 && map[i][j].borders[3] == 1) {
            ofs << '7';
            return factor * 7;
        }
        throw std::logic_error("error here in print_char");
    }

    ofs << '.';
    return 0;
}
long get_char_time(vector<vector<Square>> const& map, int i, int j) {
    int num_connects = 0;
    int num_not_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
        num_not_connects += map[i][j].borders[k] == 0 ? 1 : 0;
        // cerr << static_cast<int>(map[i][j].borders[k]) << " ";
    }
    // cerr << endl;
    assert(num_connects <= 2);
    if (num_not_connects == 4) {
        return 0;
    }


    if (num_connects == 2 && num_not_connects == 2) {
        long factor = 1 + (i) + (j)*1000;
        if (map[i][j].borders[0] == 1 && map[i][j].borders[1] == 1) {
            return factor * 11;
        }
        if (map[i][j].borders[0] == 1 && map[i][j].borders[2] == 1) {
            return factor * 2;
        }
        if (map[i][j].borders[0] == 1 && map[i][j].borders[3] == 1) {
            return factor * 13;
        }
        if (map[i][j].borders[1] == 1 && map[i][j].borders[2] == 1) {
            return factor * 5;
        }
        if (map[i][j].borders[1] == 1 && map[i][j].borders[3] == 1) {
            return factor * 3;
        }
        if (map[i][j].borders[2] == 1 && map[i][j].borders[3] == 1) {
            return factor * 7;
        }
        throw std::logic_error("error here in print_char");
    }

    return 0;
}

void print_map(vector<vector<Square>> const& map, ofstream& ofs, bool print_time = false) {
    long time = 0;
    int N = map.size();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            time += print_char(map, i, j, ofs);
        }
        ofs << endl;
    }

    if (print_time) {
        cout<<"total time is " << time << endl;
    }
}

long get_time(vector<vector<Square>> const& map) {
    long time = 0;
    int N = map.size();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            time += get_char_time(map, i, j);
        }
    }
    return time;
}

bool is_guessable(vector<vector<Square>> const& map, int i, int j) {
    int num_connects = 0;
    int num_not_connects = 0;
    for (int k = 0; k < 4; k++) {
        num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
        num_not_connects += map[i][j].borders[k] == 0 ? 1 : 0;
    }
    return num_connects == 1 && num_not_connects == 1;
}

vector<pair<int, int>> get_neighbors(int i, int j) {
    return {{i+1, j}, {i-1, j}, {i, j+1}, {j, j-1}};
}

bool in_bounds(int i, int j, int N) {
    return i >= 0 && j >= 0 && i < N && j < N;
}


bool has_closed_cycle_smaller_than(vector<vector<Square>> const & map, int i, int j, int max_cycle_size) {
    int dir_to_ignore = -1;
    int cycle_size = 0;

    int curr_i = i;
    int curr_j = j;

    while (1) {
        cycle_size++;

        if (dir_to_ignore != -1 && map[curr_i][curr_j].borders[dir_to_ignore] != 1) {
            return false;  // not in a cycle.
        }

        // follow an out
        int out_dir = -1;
        for (int k = 0; k < 4; k++) {
            if (k != dir_to_ignore && map[curr_i][curr_j].borders[k] == 1) {
                out_dir = k;
                break;
            }
        }
        if (out_dir == -1) {
            return false;
        }
        dir_to_ignore = (out_dir + 2) % 4;

        
        if (out_dir == 0) {
            curr_i --;
        } else if (out_dir == 1) {
            curr_j++;
        } else if (out_dir == 2) {
            curr_i++;
        } else if (out_dir == 3) {
            curr_j --;
        } else {
            throw runtime_error("invalid out dir");
        }
        if (curr_i == i && curr_j == j) {
            return (cycle_size) < max_cycle_size; 
        }

    }

}

int get_loop_size_at_00(vector<vector<Square>> const& map) {
    int dir_to_ignore = -1;
    int cycle_size = 0;

    int curr_i = 0;
    int curr_j = 0;

    while (1) {
        cycle_size++;

        if (dir_to_ignore != -1 && map[curr_i][curr_j].borders[dir_to_ignore] != 1) {
            return false;  // not in a cycle.
        }

        // follow an out
        int out_dir = -1;
        for (int k = 0; k < 4; k++) {
            if (k != dir_to_ignore && map[curr_i][curr_j].borders[k] == 1) {
                out_dir = k;
                break;
            }
        }
        if (out_dir == -1) {
            return false;
        }
        dir_to_ignore = (out_dir + 2) % 4;

        
        if (out_dir == 0) {
            curr_i --;
        } else if (out_dir == 1) {
            curr_j++;
        } else if (out_dir == 2) {
            curr_i++;
        } else if (out_dir == 3) {
            curr_j --;
        } else {
            throw runtime_error("invalid out dir");
        }
        if (curr_i == 0 && curr_j == 0) {
            return (cycle_size);
        }

    }
}


bool propagate(vector<vector<Square>> & map, int i, int j, int num_obstructions) {
    int N = map.size();
    unordered_set<pair<int, int>, pairhash> visited;
    visited.insert({i,j});
    deque<pair<int, int>> q;
    for (auto [ni, nj] : get_neighbors(i, j)) {
        if (in_bounds(ni, nj, map.size())) {
            q.push_back({ni,nj});
        }
    }
    while (q.size() > 0 ){
        auto n = q.front(); q.pop_front();
        if (visited.contains(n)) {
            continue;
        }
        auto [ni, nj] = n;
        visited.insert(n);
        bool modified = false;
        modified |= if_know_connects_set_not_connects(map, ni, nj);
        modified |=  if_know_not_connects_set_connects(map, ni, nj);
        if (modified) {
            if (has_closed_cycle_smaller_than(map, ni, nj, N*N-num_obstructions)) {
                return false;
            }
            for (auto [nni, nnj] : get_neighbors(ni, nj)) {
                if (in_bounds(nni, nnj, map.size())) {
                    q.push_back({nni,nnj});
                }
            }
        }
    }
    return true;
}


bool make_first_guess_and_propagate(vector<vector<Square>> & map, int i, int j, int num_obstructions) {
    assert(is_guessable(map, i, j));
    int N = map.size();
    int next = 1;
    int num_assigned = 0;
    for (int k = 0; k < 4; k++) {
        if(map[i][j].borders[k] == -1) {
            map[i][j].borders[k] = next;
            num_assigned ++;
            next = 0;
        }
    }
    assert(num_assigned == 2);
    
    if (!set_map_connections(map, i, j, map[i][j]) ){
        return false;
    }
    if (has_closed_cycle_smaller_than(map, i, j, N*N-num_obstructions)) {
        return false;
    }
    return propagate(map, i, j, num_obstructions);
}

bool make_second_guess_and_propagate(vector<vector<Square>> & map, int i, int j, int num_obstructions) {
    assert(is_guessable(map, i, j));
    int N = map.size();
    int next = 0;
    int num_assigned = 0;
    for (int k = 0; k < 4; k++) {
        if(map[i][j].borders[k] == -1) {
            map[i][j].borders[k] = next;
            num_assigned ++;
            next = 1;
        }
    }
    assert(num_assigned == 2);
    if (has_closed_cycle_smaller_than(map, i, j, N*N-num_obstructions)) {
        return false;
    }
    set_map_connections(map, i, j, map[i][j]);
    return propagate(map, i, j, num_obstructions);
}

bool check_conn_counts(vector<vector<Square>> const& map) {
    int N = map.size();
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int num_connects = 0;
            int num_not_connects = 0;
            for (int k = 0; k < 4; k++) {
                num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
                num_not_connects += map[i][j].borders[k] == 0 ? 1 : 0;
            }
            if (num_connects == 2 && num_not_connects == 2) {

            } else if (num_connects == 0 && num_not_connects == 4) {

            } else {
                return false;
            }
        }
    }
    return true;
}

int get_num_obstructions(vector<vector<Square>> const& map) {
    int N = map.size();
    int count = 0;
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            int num_connects = 0;
            int num_not_connects = 0;
            for (int k = 0; k < 4; k++) {
                num_connects += map[i][j].borders[k] == 1 ? 1 : 0;
                num_not_connects += map[i][j].borders[k] == 0 ? 1 : 0;
            }
            if (num_connects == 0 && num_not_connects == 4) {
                count ++;
            }
        }
    }
    return count;
}




int main() {
    std::string line;
    vector<string> lines;
    std::ifstream ifs("candidates.txt");
    while (std::getline(ifs, line)) {
        lines.push_back(line);
    }
    assert(lines.size() % 141 == 0);
    const int N = 140;

    vector<vector<Square>> map;

    for (int i = 0; i < N; i++) {
        vector<Square> v;
        for (int j = 0; j < N; j++) {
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

    vector<vector<vector<Square>>> candidates;

    cout << "HERE" << endl;
    for (int I = 0; I+140 < lines.size(); I+=141) {
        cout << I << endl;
        vector<vector<Square>> map_copy = map;
        for (int i = 0; i < 140; i++) {
            for (int j = 0; j < 140; j++) {
                switch (lines[I+1+i][j]) {
                    case '.':
                        continue;
                        break;
                    case '|':
                        set_map_connections(map_copy, i, j, Square{1,0,1,0});
                        break;
                    case '-':
                        set_map_connections(map_copy, i, j, Square{0, 1, 0, 1});
                        break;
                    case 'F':
                        set_map_connections(map_copy, i, j, Square{0,1,1,0});
                        break;
                    case '7':
                        set_map_connections(map_copy, i, j, Square{0,0,1,1});
                        break;
                    case 'L':
                        set_map_connections(map_copy, i, j, Square{1,1,0,0});
                        break;
                    case 'J':
                        set_map_connections(map_copy, i, j, Square{1,0,0,1});
                        break;
                    case '#': 
                        set_map_connections(map_copy, i, j, Square{0, 0, 0, 0});
                        break;
                    default: 
                        throw runtime_error("invalid character");
                        break;
                }
            }
        }
        candidates.push_back(map_copy);
    }
    

    cout << candidates.size() << endl;

    long max_time = 0;
    int max_loop_size = 0;

    for (auto candidate : candidates ) {
        int loop_size = get_loop_size_at_00(candidate);
        cout << "loop size for this one is " << loop_size  << " and time is " << get_time(candidate) << endl;

        if (loop_size > max_loop_size) {
            max_loop_size = loop_size;
            max_time = get_time(candidate);
        }
    }

    cout << "loop size for MAX  is " << max_loop_size  << " and time is " << max_time << endl;

}