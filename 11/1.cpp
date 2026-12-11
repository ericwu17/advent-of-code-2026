#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>

using namespace std;

vector<string> split_words(string line) {
    vector<string> result;
    result.push_back("");
    for (char c : line) {
        if (c != ' ') {
            result.back().push_back(c);
        } else {
            result.push_back("");
        }
    }

    return result;
}

void modify_acc(long& acc, vector<string> const& words) {
    if (words[2] == "acc") {
        acc += stol(words[4]);
    } else {
        acc = -acc + stol(words[2]);
    }
}

int main() {
   int total = 0;
    std::string line;

    long acc = 2026;

    while (std::getline(std::cin, line)) {
        vector<string> words = split_words(line);
        if (words.size() == 5) {
            modify_acc(acc, words);
        } else if (words.size() == 9) {
            string &conditional = words[7];
            long c_val = stol(words[8]);
            if (conditional == ">") {
                if (acc > c_val) {
                    modify_acc(acc, words);
                }
            } else if (conditional == "<") {
                if (acc < c_val) {
                    modify_acc(acc, words);
                }
            } else {
                throw runtime_error("invalid conditional operator");
            }

        } else {
            throw runtime_error("invalid number of words");
        }
    }
   

    std::cout << "answer is " << acc << std::endl;
}