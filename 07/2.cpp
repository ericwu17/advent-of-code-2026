#include <cassert>
#include <cmath>
#include <deque>
#include <iomanip>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <utility>
#include <sstream>
#include <algorithm>
#include <z3++.h>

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

z3::expr double_to_real(double d, z3::context& c) {
    std::ostringstream ss;
    ss << std::fixed << std::setprecision(17) << d;
    z3::expr py = c.real_val(ss.str().c_str());
    return py;
}

int main() {
    string line;

    z3::context z3context;
    z3::solver z3solver(z3context);

    while (std::getline(std::cin, line)) {
        vector<string> words =  get_words(line);
        string id = words[0];
        
        if (words[1] == "is" && words[2] == "between") {
            // A is between B and C
            string a = id;
            string b = words[3];
            string c = words[5];
            z3::expr a_x = z3context.real_const((a + "_x").c_str());
            z3::expr a_y = z3context.real_const((a + "_y").c_str());
            z3::expr b_x = z3context.real_const((b + "_x").c_str());
            z3::expr b_y = z3context.real_const((b + "_y").c_str());
            z3::expr c_x = z3context.real_const((c + "_x").c_str());
            z3::expr c_y = z3context.real_const((c + "_y").c_str());

            z3solver.add(2*a_x == b_x + c_x);
            z3solver.add(2*a_y == b_y + c_y);

            
            
        } else if (words[1] == "is" && words[2] == "at") {
            // A is at 10606,13707
            Position p = get_position(words[3]);
            z3::expr a_x = z3context.real_const((id + "_x").c_str());
            z3::expr a_y = z3context.real_const((id + "_y").c_str());

            z3solver.add(a_x == double_to_real(p.x, z3context));
            z3solver.add(a_y == double_to_real(p.y, z3context));
        } else {
            // A is -91,+60 from B
            Position p = get_position(words[2]);
            string other = words[4];
            
            z3::expr a_x = z3context.real_const((id + "_x").c_str());
            z3::expr a_y = z3context.real_const((id + "_y").c_str());
            z3::expr b_x = z3context.real_const((other + "_x").c_str());
            z3::expr b_y = z3context.real_const((other + "_y").c_str());

            z3solver.add(a_x - b_x == double_to_real(p.x, z3context));
            z3solver.add(a_y - b_y == double_to_real(p.y, z3context));

        }
    }

    if (z3solver.check() == z3::sat) {
        z3::model model = z3solver.get_model();

        z3::expr sol_x = z3context.real_const("X_x");
        z3::expr sol_y = z3context.real_const("X_y");

        long shovel_x = model.eval(sol_x, true).get_numeral_int64();
        long shovel_y = model.eval(sol_y, true).get_numeral_int64();

        cout << "answer is " << shovel_x << ", " << shovel_y << endl;


    } else {
        cout << "NO SOLUTION" << endl;
    }
}

