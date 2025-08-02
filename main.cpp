#include "tabu_search.h"
#include <iostream>
#include <vector>
#include <fstream>

int main(int argc, char* argv[]) {
    if (argc < 5) {
        std::cout << "Usage: " << argv[0] << " <input_file> <max_iter> <tabu_duration> <m>\n";
        return 1;
    }

    std::string input_file = argv[1];
    int tabu_duration = std::stoi(argv[2]);
    int max_iter = std::stoi(argv[3]);
    int m = std::stoi(argv[4]);

    std::ifstream file(input_file);

    int n, capacity;
    file >> n >> capacity;
    std::vector<int> v(n);
    std::vector<int> w(n);
    for (int i = 0; i < n; ++i) {
        file >> v[i] >> w[i];
    }
    file.close();
    TabuSearch ts(v, w, capacity, tabu_duration);
    //ts.print_values();
    
    ts.run(max_iter, m);

    return 0;
}