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



long find_prev_position(long position, long init_s_size) {
    // zero based indexing here

    if (position < init_s_size) {
        return position;
    }

    long offset = position - init_s_size + 1;

    // cout << "offset is " << offset << endl;
    
    long i = 1;
    long sum = 0;
    while (sum < offset) {
        sum += i;
        i++;
    }
    long d = sum - offset;

    // cout << sum << endl;

    i--;

    // cout << "i: " << i << endl;
    // cout << "d: " << d << endl;
    return i + (d) - 1;
}

long find_og_position(long position, long init_s_size) {
    while (position >= init_s_size) {
        position = find_prev_position(position, init_s_size);
    }
    return position;
}


int main() {
   
    int start = 1344;
    int len = 16;

    string s = "abcde";

    int init_s_size = s.size();


    cout << find_prev_position(8, init_s_size) << endl;

    int iter = 1;
    while (s.size() < 1000) {
        for (int i = (iter-1) + iter - 1; i >= iter-1; i--) {
            s.push_back(s[i]);

        }
        
        cout << s << endl;

        iter++;
    }

    for (int i = 0; i < s.size(); i++) {
        assert(s[i] == s[find_prev_position(i, init_s_size)]);
    }
    cout << "All passed" << endl;
    
    
    

    string real_s = "pwbtjcvn";
    long real_start = (1344+100000000000000) - 1;

    init_s_size = real_s.size();

    cout << "answer is: ";
    for (long i = real_start; i < real_start + 16; i++) {
        long position = find_og_position(i, init_s_size);
        cout << real_s[position];
    }
    cout << endl;

    // std::cout << "pass is " << s.substr(start-1, len) << std::endl;
}