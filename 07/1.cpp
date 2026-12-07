#include <cassert>
#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <utility>

using namespace std;

unordered_map<string, pair<double, double>> known_positions;
unordered_map<string, string> hints;




vector<string> get_words(string const& s) {
    vector<string> results;
    results.push_back("");

    for (char c: s) {
        if (c == ' ') {
            results.push_back("");
        } else {
            results.back().push_back(c);
        }
    }
    return results;
}

pair<int, int> get_position(string const& position_string) {
    string s1;
    string s2;
    int i;
    for (; i < position_string.size(); i++) {
        if (position_string[i] == ',') {
            i++;
            break;
        } else {
            s1.push_back(position_string[i]);
        }
    }
    for (; i < position_string.size(); i++) {
        s2.push_back(position_string[i]);
    }
    // cout << s1 << " | " << s2 << endl;
    return {stoi(s1), stoi(s2)};
}

void process_known_position(string const& line) {
    vector<string> words = get_words(line);
    if (words[1] == "is" && words[2] == "at") {
        pair<int, int> position = get_position(words[3]);
        known_positions[words[0]] = position;
    }
}

pair<double, double> find_pos(string const& id) {
    if (known_positions.contains(id)) {
        return known_positions[id];
    }

    vector<string> h = get_words(hints[id]);
    pair<double, double> answer{};
    if (h[1] == "is" && h[2] == "between") {
        pair<double, double> p1 = find_pos(h[3]);
        pair<double, double> p2 = find_pos(h[5]);

        // assert( (p1.first + p2.first) % 2 == 0 );
        // assert( (p1.second + p2.second) % 2 == 0 );

        

        answer =  {(p1.first + p2.first)/2.0, (p1.second + p2.second)/2.0};
    } else {
        pair<double, double> p = find_pos(h[4]);
        pair<double, double> d = get_position(h[2]);
        answer =  {(p.first + d.first), (p.second + d.second)};
    }
    cout << id << " is at " << answer.first << "," << answer.second << std::endl;
    known_positions[id] = answer;

    return answer;
}

int main() {
   int total = 0;
    std::string line;
    while (std::getline(std::cin, line)) {
        string k = get_words(line)[0];
        hints[k] = line;
        process_known_position(line);
    }

    pair<int, int> p = find_pos("SHOVEL");

    std::cout << "answer is " << p.first << "," << p.second << std::endl;
}

