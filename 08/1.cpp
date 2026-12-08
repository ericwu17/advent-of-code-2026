#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>

using namespace std;



int main() {
   
    int start = 1344;
    int len = 16;

    string s = "pwbtjcvn";

    int iter = 1;
    while (s.size() < start+len+10) {
        for (int i = (iter-1) + iter - 1; i >= iter-1; i--) {
            s.push_back(s[i]);

        }
        
        cout << s << endl;

        iter++;
    }

    std::cout << "pass is " << s.substr(start-1, len) << std::endl;
}