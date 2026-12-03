#include <iostream>
#include <vector>

bool is_bottom_edge(int i, int j1, int j2, std::vector<std::string> const& trees) {
    if (trees[i][j1] != '#' || trees[i][j2] != '#') {
        return false;
    }

    // to be the bottom edge, we need to go up by j2 - j1 rows
    int i2 = i - (j2-j1);
    if (i2 < 0) {
        return false;
    }
    if (trees[i2][j1] != '#' || trees[i2][j2] != '#') {
        return false;
    }
    return true;
}

bool is_top_edge(int i, int j1, int j2, std::vector<std::string> const& trees) {
    if (trees[i][j1] != '#' || trees[i][j2] != '#') {
        return false;
    }

    // to be the top edge, we need to go down by j2 - j1 rows
    int i2 = i + (j2-j1);
    if (i2 >= trees.size()) {
        return false;
    }
    if (trees[i2][j1] != '#' || trees[i2][j2] != '#') {
        return false;
    }
    return true;
}


int main() {
    std::vector<std::string> trees;
    std::string line;
    while (std::getline(std::cin, line)) {
        trees.push_back(line);
    }

    int N = trees.size();
    if (N != trees[0].size()) {
        std::cout << "error, size is not square" << std::endl;
        exit(1);
    }

    int square_count = 0;
    for (int i = 0; i < N; i++) {
        for (int j1 = 0; j1 < N; j1++) {
            for (int j2 = j1 + 1; j2 < N; j2++) {
                if (is_bottom_edge(i, j1, j2, trees)) {
                    square_count ++;
                }
                // if (is_top_edge(i, j1, j2, trees)) {
                //     square_count ++;
                // }

            }
        }
    }


    std::cout << "square count is " << square_count << std::endl;


}