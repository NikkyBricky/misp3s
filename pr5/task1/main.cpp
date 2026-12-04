#include <algorithm>
#include <fstream>
#include <iostream>
#include <numeric>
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

    int count;
    if (!(input >> count) || count <= 0 || count % 2 != 0){
        std::cerr << "Expected a positive even card count\n";
        return 1;
    }

    std::vector<int> cards;
    for (int i = 0; i < count; ++i){
        int card;
        if (!(input >> card)){
            std::cerr << "Cannot read card value\n";
            return 1;
        }

        cards.push_back(card);
    }

    std::sort(cards.begin(), cards.end());
    auto middle = cards.begin() + count / 2;
    auto minSum = std::accumulate(cards.begin(), middle, 0LL);
    auto maxSum = std::accumulate(middle, cards.end(), 0LL);

    std::ofstream output(argv[2]);
    output << maxSum - minSum << '\n';
    output.close();
    if (!output){
        std::cerr << "Cannot write output file\n";
        return 1;
    }
}
