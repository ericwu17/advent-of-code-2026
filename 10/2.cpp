#include <cmath>
#include <deque>
#include <iostream>
#include <queue>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>

using namespace std;

struct pairhash {
public:
  template <typename T, typename U>
  std::size_t operator()(const std::pair<T, U> &x) const
  {
    return std::hash<T>()(x.first) ^ (std::hash<U>()(x.second) << 1);
  }
};

struct vechash {
public:
    std::size_t operator()(std::vector<pair<unsigned char, unsigned char>> const& vec) const {
        std::size_t seed = vec.size();
        for(auto& i : vec) {
            seed ^= pairhash{}(i) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
        }
        return seed;
    }
};

vector<vector<int>> dists_map_heuristics;

void apply_move_to_robots(vector<string> const& region, vector<pair<unsigned char, unsigned char>> & robots, int di, int dj) {
    // note: we know a robot will not move out of the screen, since each group is bounded by '#'
    for (auto & [i, j] : robots) {
        if (region[i+di][j+dj] != '#') {
            i += di;
            j += dj;
        }
    }
}

vector<vector<bool>> generate_does_ignores(vector<bool> const& can_ignore_move) {
    // TODO:
    int N = can_ignore_move.size();
    int true_count = 0;
    for (int i = 0; i < can_ignore_move.size(); i++) {
        if (can_ignore_move[i]) {
            true_count ++;
        }
    }
    int MAX = 1 << true_count;
    vector<vector<bool>> result;
    for (int bools = 0; bools < MAX; bools ++) {
        vector<bool> t(can_ignore_move.size(), false);
        int ci = 0;
        for (int i = 0; i < N; i++) {
            if (can_ignore_move[i] ) {
                if (bools & (1 << ci)) {
                    t[i] = true;
                }
                ci ++;
            }
        }

        result.push_back(t);
    }
    return result;
}

// void apply_move_reverse(vector<pair<int, int>> robots, vector<string> const& region, vector<vector<pair<int, int>>>& moves, int di, int dj) {
//     vector<bool> can_ignore_move(robots.size(), false);
//     for (int i = 0; i < robots.size(); i++) {
//         auto [x, y] = robots[i];
//         if (region[x + di][y + dj] == '#') {
//             can_ignore_move[i] = true;
//         }
//     }

//     vector<vector<bool>> does_ignores_moves = generate_does_ignores(can_ignore_move);
//     for (auto din : does_ignores_moves) {
//         vector<pair<int, int>> robots_copy = robots;
//         for (int I = 0; I < robots.size(); I++) {
//             if (din[I]) {
//                 continue;
//             } else {
//                 auto [i, j] = robots[I];
//                 if (region[i-di][j-dj] == '#') {
//                     continue;
//                 }
//                 robots[I] = {i-di, j-dj};
//             }
//         }
//         moves.push_back(robots_copy);
//     }

// }

// vector<vector<pair<int, int>>> apply_moves_reverse(vector<pair<int, int>> robots, vector<string> const& region) {
//     vector<vector<pair<int, int>>> result;
//     apply_move_reverse(robots, region, result, 0, 1);
//     apply_move_reverse(robots, region, result, 0, -1);
//     apply_move_reverse(robots, region, result, 1, 0);
//     apply_move_reverse(robots, region, result, -1, 0);
//     return result;
// }

void calculate_heuristics(vector<string> const& region, vector<pair<unsigned char, unsigned char>> safes) {
    dists_map_heuristics = {};
    for (int i = 0; i < region.size(); i++) {
        vector<int> row{};
        for (int j = 0; j < region[0].size(); j++) {
            row.push_back(-1);
        }
        dists_map_heuristics.push_back(row);
    }
    
    unordered_set<pair<unsigned char, unsigned char>, pairhash> visited;
    deque<pair<unsigned char, unsigned char>> q;
    deque<int> dists;
    for (auto p : safes) {
        q.push_back(p);
        dists.push_back(0);
    }
    while (q.size() > 0) {
        auto [i, j] = q.front(); q.pop_front();
        int dist = dists.front(); dists.pop_front();

        if (visited.contains({i,j})) {
            continue;
        }
        visited.insert({i,j});
        if (region[i][j] == '#') {
            continue;
        }
        dists_map_heuristics[i][j] = dist;

        q.push_back({i+1, j});
        q.push_back({i-1, j});
        q.push_back({i, j+1});
        q.push_back({i, j-1});
        dists.push_back(dist + 1);
        dists.push_back(dist + 1);
        dists.push_back(dist + 1);
        dists.push_back(dist + 1);
    }
}

int get_heur(vector<pair<unsigned char, unsigned char>> const& state) {
    int max = 0;

    for (auto [i, j] : state) {
        int h = dists_map_heuristics[i][j];
        if (h > max) {
            max = h;
        }
    }

    return max;
}

long get_region_instructions(vector<string> const& region) {
    long count = 0;

    vector<pair<unsigned char, unsigned char>> robots;
    vector<pair<unsigned char, unsigned char>> safes;

    

    for (int i = 0; i < region.size(); i++) {
        for (int j = 0; j < region[i].size(); j++) {
            if (region[i][j] == '@') {
                robots.push_back({i, j});
            } else if (region[i][j] == 'S') {
                safes.push_back({i, j});
            }
        }
    }

    calculate_heuristics(region, safes);

    for (int i = 0; i < dists_map_heuristics.size(); i++) {
        for (int j = 0; j < dists_map_heuristics[i].size(); j++) {
            cout << dists_map_heuristics[i][j] << '\t';
        }
        cout << endl;
    }

    struct PQElem {
        vector<pair<unsigned char, unsigned char>> state;
        int dist;
        int priority;

        bool operator<(PQElem const& other) const {
            return this->priority > other.priority;
        }
    };

    unordered_map<vector<pair<unsigned char, unsigned char>>, int, vechash> visited;
    priority_queue<PQElem> pq;
    int max_d = 0;
    pq.push({
        robots,
        0,
        0 + get_heur(robots)
    });
    


    while (pq.size() > 0) {
        {
            PQElem elem = pq.top(); pq.pop();

            int curr_dist = elem.dist;
            robots = elem.state;

            if (visited.contains(robots)) {
                continue;
            }
            visited[robots] = curr_dist;
            
            if (robots == safes) {
                return curr_dist;
            }
            if (curr_dist > max_d) {
                max_d = curr_dist;
                cout << "d=" << curr_dist << endl;
            }

            vector<pair<unsigned char, unsigned char>> robots2 = robots;
            vector<pair<unsigned char, unsigned char>> robots3 = robots;
            vector<pair<unsigned char, unsigned char>> robots4 = robots;

            apply_move_to_robots(region, robots, 0, 1);
            apply_move_to_robots(region, robots2, 0, -1);
            apply_move_to_robots(region, robots3, 1, 0);
            apply_move_to_robots(region, robots4, -1, 0);

            pq.push({robots, curr_dist+1, curr_dist+1+get_heur(robots)});
            pq.push({robots2, curr_dist+1, curr_dist+1+get_heur(robots2)});
            pq.push({robots3, curr_dist+1, curr_dist+1+get_heur(robots3)});
            pq.push({robots4, curr_dist+1, curr_dist+1+get_heur(robots4)});
            
        }
    }

    return count;
}

int main() {
    vector<vector<string>> regions;
    regions.push_back({});
    std::string line;
    while (std::getline(std::cin, line)) {
        if (line.size() > 0) {
            regions.back().push_back(line);
        } else {
            regions.push_back({});
        }
    }

    // cout << regions.size() << endl;
    // for (int i = 0; i < regions.size(); i++) {
    //     cout << regions[i].size() << " ";
    // }

    long product = 1;
    for (auto const& region : regions) {
        long r_i = get_region_instructions(region);
        cout << "This region has " << r_i << endl;
        product *= r_i;
    }
   

    std::cout << "answer is " << product << std::endl;
}