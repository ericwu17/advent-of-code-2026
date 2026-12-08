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
#include <algorithm>

using namespace std;

struct Position {
    double x;
    double y;
    auto operator<=>(Position const& p) const = default;

    Position operator+(Position const& other) const {
        return {this->x + other.x, this->y + other.y};
    }
    Position operator-(Position const& other) const {
        return {this->x - other.x, this->y - other.y};
    }
    Position operator-() const {
        return {-this->x, -this->y};
    }
    Position operator*(double scalar) const {
        return {this->x * scalar, this->y * scalar};
    }
    Position operator+=(Position const& other) {
        *this = *this + other;
        return *this;
    }
};

std::ostream& operator << (std::ostream& o, const Position& p)
{
    o  << p.x << "," << p.y;
    return o;
}

// known is represented as an empty "others", and offset is the known location
struct Hint {
    Position offset;
    vector<pair<double, string>> others;
};

std::ostream& operator<< (std::ostream& o, const Hint& h) {
    o << h.offset;
    for (auto const& [coeff, name] : h.others) {
        cout << " + " << coeff << "*" << name;
    }
    return o;
}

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

Position get_position(string const& position_string) {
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
    return {static_cast<double>(stoi(s1)), static_cast<double>(stoi(s2))};
}

void log_known(
    string k,
    Position p,
    unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    if (!known_positions.contains(k)) {
        cout << "found " << k << " at position " << p << endl;
        known_positions[k] = p;
    } else {
        if (known_positions[k] != p) {
            cout << "error on " << k << endl;
            cout <<  " new: " << p << endl;
            cout <<  "prev: " << known_positions[k] << endl;
            exit(1);
        }
        // cout << "re logged " << k << endl;
    }
}

void find_knowns_from_hints(unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    for (auto & [k, v] : hints) {
        for (Hint h : v) {
            if (h.others.size() == 0) {
                Position p = h.offset;
                log_known(k, p, hints, known_positions);
            }
        }
    }
}

void plug_in_knowns(
    unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    for (auto & [k, v] : hints) {
        for (Hint& h : v) {
            Position acc{0, 0};
            vector<pair<double, string>> new_others;
            for (pair<double, string> other : h.others) {
                string other_name = other.second;
                double other_coeff = other.first;
                if (known_positions.contains(other_name)) {
                    acc += (known_positions[other_name] * other_coeff);
                } else {
                    new_others.push_back(other);
                }
            }
            if (new_others.size() < h.others.size()) {
                h.others = new_others;
                h.offset += acc;
            }
        }
    }
}

bool contains_hint(
    unordered_map<string, vector<Hint>> & hints,
    string id1, 
    string id2
) {
    for (Hint hint : hints[id1]) {
        if (hint.others.size() == 1 && hint.others[0].second == id2) {
            return true;
        }
    }
    for (Hint hint : hints[id2]) {
        if (hint.others.size() == 1 && hint.others[0].second == id1) {
            return true;
        }
    }
    return false;
}

bool hints_match(Hint h1, Hint h2, int h1i, int h2i) {
    // for this to match, h1 - h1i has to be fully contained in h2.
    // and h2 - h2i has to be fully contained in h1.

    for (int i = 0; i < h1.others.size(); i++) {
        if (i == h1i) {continue;}
        bool found = false;
        for (int j = 0; j < h2.others.size(); j++) {
            if (j == h2i) {continue;}
            if (h2.others[j] == h1.others[i]) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }

    for (int i = 0; i < h2.others.size(); i++) {
        if (i == h2i) {continue;}
        bool found = false;
        for (int j = 0; j < h1.others.size(); j++) {
            if (j == h1i) {continue;}
            if (h1.others[j] == h2.others[i]) {
                found = true;
            }
        }
        if (!found) {
            return false;
        }
    }

    return true;
}

void add_transitive_hints(
    unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    for (auto & [k, v] : hints) {
        if (known_positions.contains(k)) {
            continue;
        }
        for (int i = 0; i < v.size(); i++) {
            for (int j = i+1; j < v.size(); j++) {
                Hint h1 = v[i];
                Hint h2 = v[j];

                for (int h1i = 0; h1i < h1.others.size(); h1i++) {
                    for (int h2i = 0; h2i < h2.others.size(); h2i++) {
                        // check if h1 - h1i and h2-h2i match

                        if (h1.others[h1i].first != h2.others[h2i].first) {
                            continue;
                        }
                        int overall_coeff = h1.others[h1i].first;
                        if (abs(overall_coeff) < 0.0001) {
                            continue;
                        }

                        if (hints_match(h1, h2, h1i, h2i)) {
                            string id1 = h1.others[h1i].second;
                            string id2 = h2.others[h2i].second;
                            if (id1 == id2) {
                                continue;
                            }
                            Position disp1 = h1.offset;
                            Position disp2 = h2.offset;
                            if (!contains_hint(hints, id1, id2)) {
                                cout << "Adding a hint between " << id1 << " and " << id2 << endl;
                                hints[id1].push_back({(disp2-disp1) * (1.0/overall_coeff), {{1.0, id2}}});
                                hints[id2].push_back({(disp1-disp2) * (1.0/overall_coeff), {{1.0, id1}}});
                            }
                        }
                    }
                }
            }
        }
    }
}

void substitute_unknowns(
    unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    for (auto & [k, v] : hints) {
        if (known_positions.contains(k)) {
            continue;
        }
        for (int index = 0; index < v.size(); index++) {
            Hint hint = v[index];
            for (int i = 0; i < hint.others.size(); i++) {
                string id = hint.others[i].second;
                double coeff = hint.others[i].first;
                // check the hints in id for single substitutions available.
                for (Hint const& h2 : hints[id]) {
                    if (h2.others.size() == 1 && h2.others[0].first == 1.0) {
                        string new_id = h2.others[0].second;
                        Hint new_hint = hint;
                        new_hint.others[i].second = new_id;
                        new_hint.offset += (h2.offset * coeff);

                        std::sort(new_hint.others.begin(), new_hint.others.end(), 
                            [](auto a, auto b) {return a.second < b.second;}
                        );

                        // if new_hint is not contained, add it.
                        double found = false;
                        for (Hint h : v) {
                            if (h.others == new_hint.others) {
                                found = true;
                            }
                        }
                        if (!found) {
                            v.push_back(new_hint);
                        }
                    }
                }
            }
        }
    }
}

void find_hints_of_same_form(
    unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    for (auto  [id1, hints1] : hints) {
        for (auto  [id2, hints2] : hints) {
            if (known_positions.contains(id1) || known_positions.contains(id2)) {
                continue;
            }
            if (id1 == id2 || contains_hint(hints, id1, id2)) {
                continue;
            }
            bool added = false;

            for (int i1 = 0; i1 < hints1.size(); i1++) {
                for (int i2 = 0; i2 < hints2.size(); i2++) {
                    Hint h1 = hints1[i1];
                    Hint h2 = hints2[i2];
                    Position d1 = h1.offset;
                    Position d2 = h2.offset;
                    if (h1.others == h2.others) {
                        hints[id1].push_back({d1-d2, {{1.0, id2}}});
                        hints[id2].push_back({d2-d1, {{1.0, id1}}});

                        added = true;
                        break;
                    }
                }
                if (added) {
                    break;
                }
            }
            
        }
    }
}

// sorts the multi-term things, alphabetically
void normalize_hints(
    unordered_map<string, vector<Hint>> & hints,
    unordered_map<string, Position> & known_positions
) {
    for (auto & [k, v] : hints) {
        for (auto & hint : v) {
            std::sort(hint.others.begin(), hint.others.end(), 
                [](auto a, auto b) {return a.second < b.second;}
            );

        }
    }
}

void print_all_hints(
    unordered_map<string, vector<Hint>> const& hints,
    unordered_map<string, Position> const& known_positions
) {
    for (auto const& [k, v] : hints) {
        cout << "Hints for " << k << " (" << v.size() << ")" ;
        if (known_positions.contains(k)) {
            cout << " [KNOWN] ";
        }
        cout << endl;
        for (Hint const& hint : v)  {
            cout << hint << endl;
        }
    }
}

int main() {
    string line;
    
    unordered_map<string, vector<Hint>> hints;
    unordered_map<string, Position> known_positions;

    while (std::getline(std::cin, line)) {
        vector<string> words =  get_words(line);
        string id = words[0];
        
        if (words[1] == "is" && words[2] == "between") {
            // A is between B and C
            string a = id;
            string b = words[3];
            string c = words[5];
            vector<pair<double, string>> others_a = {{0.5, b}, {0.5, c}};
            vector<pair<double, string>> others_b = {{2.0, a}, {-1.0, c}};
            vector<pair<double, string>> others_c = {{2.0, a}, {-1.0, b}};
            hints[a].push_back({{0, 0}, others_a});
            hints[b].push_back({{0, 0}, others_b});
            hints[c].push_back({{0, 0}, others_c});
            
        } else if (words[1] == "is" && words[2] == "at") {
            // A is at 10606,13707
            Position p = get_position(words[3]);
            known_positions[id] = p;
            hints[id].push_back({p, {}});
        } else {
            // A is -91,+60 from B
            Position p = get_position(words[2]);
            Position neg_p = -p;
            string other = words[4];
            hints[id].push_back({p, {{1.0, other}}});
            hints[other].push_back({neg_p, {{1.0, id}}});
        }
    }
    normalize_hints(hints, known_positions);
    print_all_hints(hints, known_positions);


    for (int i = 0; i < 20; i++) {
        add_transitive_hints(hints, known_positions);
        find_knowns_from_hints(hints, known_positions);
        plug_in_knowns(hints, known_positions);
    }


    add_transitive_hints(hints, known_positions);
    substitute_unknowns(hints, known_positions);
    find_knowns_from_hints(hints, known_positions);
    plug_in_knowns(hints, known_positions);
    find_hints_of_same_form(hints, known_positions);

    add_transitive_hints(hints, known_positions);
    substitute_unknowns(hints, known_positions);
    find_knowns_from_hints(hints, known_positions);
    plug_in_knowns(hints, known_positions);
    find_hints_of_same_form(hints, known_positions);

    
    for (int i = 0; i < hints.size(); i++) {
        cout << "ITER " << i << endl;
        // cout << "================================================================================" << endl;
        // print_all_hints(hints, known_positions);
        // cout << "================================================================================" << endl;

        add_transitive_hints(hints, known_positions);
        substitute_unknowns(hints, known_positions);
        find_knowns_from_hints(hints, known_positions);
        plug_in_knowns(hints, known_positions);
        find_hints_of_same_form(hints, known_positions);
    }
    cout << "================================================================================" << endl;

    print_all_hints(hints, known_positions);





    // pair<double, double> p = known_positions["X"];
    // std::cout << "answer is " << p.first << "," << p.second << std::endl;
}

