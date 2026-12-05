#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>


int replace_digits(int n, int old_d, int new_d) {
    if (n == 0) {
        if (old_d == 0) {
            return new_d;
        } else {
            return 0;
        }
    }
    std::vector<int> digits;
    while (n > 0) {
        int rem = n % 10;
        n = n/10;
        digits.push_back(rem);
    }
    for (int i = 0; i < digits.size(); i++) {
        if (digits[i] == old_d) {
            digits[i] = new_d;
        }
    }
    
    int answer = 0;
    int digit_val = 1;
    for (int i = 0; i < digits.size(); i++) {
        answer += digit_val * digits[i];
        digit_val = digit_val * 10;
    }

    return answer;
}

int to_octal(int n) {
    if (n == 0) {
        return 0;
    }
    std::vector<int> octal_digits;
    while (n > 0) {
        int rem = n % 8;
        n = n/8;
        octal_digits.push_back(rem);
    }

    int answer = 0;
    int digit_val = 1;
    for (int i = 0; i < octal_digits.size(); i++) {
        answer += digit_val * octal_digits[i];
        digit_val = digit_val * 10;
    }

    return answer;
}

// returns numbers reachable after exactly 1 press
std::vector<int> reachable_nums_from(int n) {
    std::vector<int> reachables;

    reachables.push_back(n * 7);
    reachables.push_back(n * 5);
    reachables.push_back(n / 10);  // bksp
    reachables.push_back(replace_digits(n, 1, 9));
    reachables.push_back(replace_digits(n, 0, 2));
    reachables.push_back(n * 10 + 9);
    reachables.push_back(n * 10 + 7);
    reachables.push_back(to_octal(n));
    reachables.push_back(n / 2);

    std::vector<int> reachables_dedup;

    for (int k : reachables) {
        bool contained = false;
        for (int j : reachables_dedup) {
            if (k == j) {
                contained = true;
            }
        }
        if (! contained && k <= 9999) {
            reachables_dedup.push_back(k);
        }
    }

    return reachables_dedup;
}

int main() {
    // std::cout << to_octal(123) << std::endl;
    // std::cout << to_octal(173) << std::endl;
    // exit(0);



    // std::cout << replace_digits(101, 1, 8) << std::endl;

    // exit(0);




    std::deque<int> q;
    std::deque<int> depths;
    std::unordered_set<int> reachables;

    q.push_back(0);
    depths.push_back(0);

    while (q.size() > 0) {
        int x = q.front();
        q.pop_front();
        int depth = depths.front();
        depths.pop_front();

        if (reachables.contains(x)) {
            continue;
        }
        reachables.insert(x);
        // if (depth >= 3) {
        //     continue;
        // }
        std::vector<int> further_ones = reachable_nums_from(x);
        for (int further_one : further_ones) {
            if (!reachables.contains(further_one)) {
                q.push_back(further_one);
                depths.push_back(depth+1);
            }
        }
    }

    int total = 0;
    for (int r : reachables) {
        total += r;
    }

    std::cout << "answer is " << total << std::endl;


}