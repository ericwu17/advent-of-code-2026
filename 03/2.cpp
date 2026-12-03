#include <iostream>
#include <vector>

bool has_tree(int i, int j, std::vector<std::string> const& trees) {
    if (i < 0 || i >= trees.size() || j < 0 || j >= trees.size()) {
        return false;
    }
    return trees[i][j] == '#';
}

bool is_top_edge(int i, int j, int i2, int j2, std::vector<std::string> const& trees) {
    if (trees[i][j] != '#' || trees[i2][j2] != '#') {
        return false;
    }

    // take p2 - p1, rotate clockwise by 90 degrees
    int di = j2 - j;
    int dj = i - i2;


    if (!has_tree(i + di, j+dj, trees)) {
        return false;
    }
    if (!has_tree(i2 + di, j2+dj, trees)) {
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
        for (int j = 0; j < N; j++) {
            for (int i2 = 0; i2 <= i; i2++) {
                for (int j2 = j+1; j2 < N; j2++) {
                    if (is_top_edge(i, j, i2, j2, trees)) {
                        std::cout << i << ' ' << j << " / " << i2 << ' ' << j2 << std::endl;
                        square_count ++;
                    }
                }
            }
        }
    }


    std::cout << "square count is " << square_count << std::endl;


}