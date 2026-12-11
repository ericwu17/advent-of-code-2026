#include <cassert>
#include <climits>
#include <cmath>
#include <deque>
#include <iostream>
#include <string>
#include <stdexcept>
#include <unordered_map>
#include <vector>
#include <unordered_set>
#include <algorithm>

using namespace std;



bool matches_condition(long acc_val, vector<string> const& words) {
    assert(words.size() == 9);

    string const&conditional = words[7];
    long c_val = stol(words[8]);
    if (conditional == ">") {
        return (acc_val > c_val);
    } else if (conditional == "<") {
        return (acc_val < c_val);
    } else {
        throw runtime_error("invalid conditional operator");
    }
}

bool has_conditional(vector<string> const& words) {
    return words.size() == 9;
}


struct Interval {
public:
    long min;
    long max;
    long count;

    Interval negated() const {
        return Interval {
            negate_long(max),
            negate_long(min),
            count,
        };
    }

    Interval shifted(long d) const {
        return Interval {
            add_longs(min, d),
            add_longs(max, d),
            count,
        };
    }

    void print() const {
        cout << "    ";
        print_long(min);
        cout << " to ";
        print_long(max);
        cout << " count: " << count << endl;
    }

    pair<Interval, Interval> splitted_at(long x) const {
        print();
        assert(min <= x && x+1 <= max);
        return {
            Interval {
                min, x, count
            },
            Interval {
                x+1, max, count
            }
        };
    }

    Interval static infinite_interval() {
        return Interval {
            LONG_MIN,
            LONG_MAX,
            1
        };
    }

    void static print_long(long d) {
        if (d == LONG_MIN) {
            cout << "-INF";
        } else if (d == LONG_MAX) {
            cout << "+INF";
        } else {
            cout << d;
        }
    }



private:
    long static negate_long(long x) {
        if (x == LONG_MIN) {
            return LONG_MAX;
        } else if (x == LONG_MAX) {
            return LONG_MIN;
        } else {
            return -x;
        }
    }
    long static add_longs(long x, long diff) {
        if (x == LONG_MIN || x == LONG_MAX) {
            return x;
        } else {
            return x + diff;
        }
    }
};

struct IntervalList {
public:
    vector<Interval> intervals;
    IntervalList () {
        intervals.push_back(Interval::infinite_interval());
    }
    IntervalList(vector<Interval> v) : intervals(v) {}

    void negate() {
        for (Interval& i : intervals) {
            i = i.negated();
        }
        std::reverse(intervals.begin(), intervals.end());
    }

    void shift(long d) {
        for (Interval& i : intervals) {
            i = i.shifted(d);
        }
    }

    void print() const {
        for (Interval const& i : intervals) {
            i.print();
        }
    }

    long query_count(long x) const {
        for (Interval const& i : intervals) {
            if (x <= i.max) {
                return i.count;
            }
        }

        throw std::runtime_error("something wrong with this interval list in query_count");
    }

    void assert_in_normal_form() const {
        assert(intervals.size() > 0);
        assert(intervals[0].min == LONG_MIN);
        long prev = intervals[0].max;
        for (int i = 1; i < intervals.size(); i++) {
            assert(intervals[i].min == prev + 1);
            assert(intervals[i].max >= intervals[i].min);
            prev = intervals[i].max;
        }
        assert(prev == LONG_MAX);
    }

    pair<IntervalList, IntervalList> splitted_at(long split_point) const {
        IntervalList l1(vector<Interval>{});
        IntervalList l2(vector<Interval>{});

        int i = 0;
        while (i < intervals.size()) {
            if (split_point >= intervals[i].max) {
                l1.intervals.push_back(intervals[i]);
                i++;
            } else {
                break;
            }
        }
        if (i == intervals.size()) {
            throw runtime_error("probably an error here, why are we splitting at infinity?");
        }
        if (intervals[i].min <= split_point && split_point+1 <= intervals[i].max) {
            auto [i1, i2] = intervals[i].splitted_at(split_point);
            l1.intervals.push_back(i1);
            l2.intervals.push_back(i2);
            i++;
        }
        while (i < intervals.size()) {
            l2.intervals.push_back(intervals[i]);
            i++;
        }

        return {l1, l2};
    }

    void add_zeros_on_empty_boundaries() {
        assert(intervals.size() > 0);
        if (intervals.front().min > LONG_MIN) {
            intervals.insert(intervals.begin(), Interval{LONG_MIN, intervals.front().min - 1, 0});
        }
        if (intervals.back().max < LONG_MAX) {
            intervals.push_back( Interval{intervals.back().max + 1, LONG_MAX, 0});
        }
    }


    void take_line(vector<string> const& words) {
        if (!has_conditional(words)) {
            long val = 0;
            if (words[2] == "acc") {
                val = stol(words[4]);
            } else {
                val = stol(words[2]);
                negate();
            }
            shift(val);
        } else {
            string const& cond = words[7];
            long cond_val = stol(words[8]);

            long split_point = cond == ">" ? (cond_val) : (cond_val - 1);
            
            auto [l1, l2] = splitted_at(split_point);

            vector<string> words_unconditional(words.begin(), words.begin() + 5);

            // cout << "DEBUGGING (l1)" << endl;
            // l1.print();
            // cout << "DEBUGGING (l2)" << endl;
            // l2.print();

            if (cond == ">") {
                l2.take_line(words_unconditional);
            } else {
                l1.take_line(words_unconditional);
            }
            l1.add_zeros_on_empty_boundaries();
            l2.add_zeros_on_empty_boundaries();
            // cout << "DEBUGGING (l1)" << endl;
            // l1.print();
            // cout << "DEBUGGING (l2)" << endl;
            // l2.print();

            deque<Interval> q1(l1.intervals.begin(), l1.intervals.end());
            deque<Interval> q2(l2.intervals.begin(), l2.intervals.end());

            // merge l1 and l2 now!
            assert(q1.size() > 0 && q2.size() > 0);
            intervals.clear();

            long c = min(q1.front().min, q2.front().min);
            while (q1.front().max < q2.front().min) {
                intervals.push_back(q1.front()); q1.pop_front();
            }
            while (q2.front().max < q1.front().min) {
                intervals.push_back(q2.front()); q2.pop_front();
            }
            if (q1.front().min < q2.front().min) {
                auto [i1, i2] = q1.front().splitted_at(q2.front().min - 1);
                intervals.push_back(i1);
                q1.front() = i2;
            } else if (q2.front().min < q1.front().min) {
                
                auto [i1, i2] = q2.front().splitted_at(q1.front().min - 1);
                intervals.push_back(i1);
                q2.front() = i2;
            }

            cout << "SAME MIN NOW" << endl;

            // now, both queues have the same min, and it will remain like this until one queue is fully depleted.
            while (q1.size() > 0 && q2.size() > 0) {
                if (q1.front().max < q2.front().max) {
                    Interval i = q1.front(); q1.pop_front();
                    i.count += q2.front().count;
                    auto [t1, t2] = q2.front().splitted_at(i.max);
                    q2.front() = t2;
                    intervals.push_back(i);
                } else if (q2.front().max < q1.front().max) {
                    Interval i = q2.front(); q2.pop_front();
                    i.count += q1.front().count;
                    auto [t1, t2] = q1.front().splitted_at(i.max);
                    q1.front() = t2;
                    intervals.push_back(i);
                } else {
                    Interval i = q1.front(); q1.pop_front();
                    i.count += q2.front().count; q2.pop_front();
                    intervals.push_back(i);
                }
            }
            while (q1.size() > 0) {
                intervals.push_back(q1.front());
                q1.pop_front();
            }
            while (q2.size() > 0) {
                intervals.push_back(q2.front());
                q2.pop_front();
            }
            

            add_zeros_on_empty_boundaries();
        }
    }
};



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



int main() {
    vector<string> lines;
    std::string line;

    while (std::getline(std::cin, line)) {
        lines.push_back(line);
    }

    IntervalList il{};

    // auto [l1, l2] = il.splitted_at(17);

    // cout << "DEBUGGING" << endl;
    // l1.print();
    // cout << "DEBUGGING" << endl;
    // l2.print();
    // exit(1);


    int lines_processed = 0;
    for (auto it = lines.begin(); it < lines.end(); it++) {
        lines_processed ++;
        cout << "starting processing line: " << lines_processed << endl;


        vector<string> words = split_words(*it);
        assert(words.size() == 5 || words.size() == 9);


        il.take_line(words);
        il.print();
        il.assert_in_normal_form();



        
        cout << "processed: " << lines_processed << endl;
    }
   

    std::cout << "at the end, answer is " << il.query_count(2026) << std::endl;
}