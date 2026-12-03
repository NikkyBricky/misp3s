#include <algorithm>
#include <fstream>
#include <iostream>
#include <vector>

int main(int argc, char* argv[]) {
    if (argc != 3){
        std::cerr << "Usage: " << argv[0] << " input_file output_file\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    if (!input){
        std::cerr << "Cannot open input file\n";
        return 1;
    }

    std::vector<int> values;
    int value;
    while (input >> value){
        values.push_back(value);
    }

    if (input.bad() || !input.eof()){
        std::cerr << "Cannot read input file\n";
        return 1;
    }

    auto end = std::unique(values.begin(), values.end());
    auto ones = std::count(values.begin(), end, 1);
    auto zeros = std::count(values.begin(), end, 0);

    std::ofstream output(argv[2]);
    output << ones << ' ' << zeros << '\n';
    output.close();
    if (!output){
        std::cerr << "Cannot write output file\n";
        return 1;
    }
}
