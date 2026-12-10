#include <cmath>
#include <deque>
#include <iostream>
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
    return std::hash<T>()(x.first) ^ std::hash<U>()(x.second);
  }
};

long get_robot_distance(vector<string> const& region, int i, int j) {
    deque<pair<int, int>> q;
    deque<int> dists;
    q.push_back({i, j});
    dists.push_back(0);
    unordered_set<pair<int, int>, pairhash> visited;

    while (q.size() > 0) {
        auto [ci, cj] = q.front(); q.pop_front();
        auto curr_dist = dists.front(); dists.pop_front();

        if (visited.contains({ci, cj})) {
            continue;
        }
        visited.insert({ci, cj});
        if (ci < 0 || ci >= region.size() || cj < 0 || cj >= region[i].size()) {
            continue;
        }
        if (region[ci][cj] == '#') {
            continue;
        }
        if (region[ci][cj] == 'S') {
            return curr_dist;
        }

        q.push_back({ci+1, cj});
        q.push_back({ci-1, cj});
        q.push_back({ci, cj+1});
        q.push_back({ci, cj-1});
        dists.push_back(curr_dist + 1);
        dists.push_back(curr_dist + 1);
        dists.push_back(curr_dist + 1);
        dists.push_back(curr_dist + 1);
    }


    throw logic_error("get_robot_distance logic error");
}

long get_region_instructions(vector<string> const& region) {
    long count = 0;

    for (int i = 0; i < region.size(); i++) {
        for (int j = 0; j < region[i].size(); j++) {
            if (region[i][j] == '@') {
                count += get_robot_distance(region, i, j);
            }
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
        product *= get_region_instructions(region);
    }
   

    std::cout << "answer is " << product << std::endl;
}