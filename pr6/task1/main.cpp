#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <iterator>
#include <vector>

void printValues(const std::vector<int>& values) {
    if (!values.empty()){
        std::copy(values.begin(), values.end() - 1, std::ostream_iterator<int>(std::cout, " "));
        std::cout << values.back();
    }

    std::cout << '\n';
}

int main(int argc, char* argv[]) {
    if (argc != 2){
        std::cerr << "Expected one input file argument\n";
        return 1;
    }

    std::ifstream input(argv[1]);
    int count, a, b;
    if (!(input >> count >> a >> b) || count < 0){
        std::cerr << "Cannot read array size and range\n";
        return 1;
    }

    std::vector<int> values;
    const auto size = static_cast<std::size_t>(count);
    for (std::size_t i = 0; i < size; ++i){
        int value;
        if (!(input >> value)){
            std::cerr << "Cannot read array element\n";
            return 1;
        }

        values.push_back(value);
    }

    printValues(values);
    auto outsideRange = std::remove_if(values.begin(), values.end(), [a, b](int value){
        return value < a || value > b;
    });
    values.erase(outsideRange, values.end());
    printValues(values);

    auto maximum = std::max_element(values.begin(), values.end());
    auto excluded = values.end();
    if (maximum != values.end()){
        excluded = std::find_if(maximum + 1, values.end(), [](int value){
            return value % 2 == 0;
        });
    }

    auto position = std::distance(values.begin(), excluded) + 1;
    int excludedValue = 0;
    bool hasExcluded = excluded != values.end();
    if (hasExcluded){
        excludedValue = *excluded;
        values.erase(excluded);
    }

    printValues(values);
    if (hasExcluded){
        std::cout << position << ' ' << excludedValue << '\n';
    }
    else {
        std::cout << -1 << '\n';
    }

    auto positives = std::count_if(values.begin(), values.end(), [](int value){
        return value > 0;
    });
    auto negatives = std::count_if(values.begin(), values.end(), [](int value){
        return value < 0;
    });
    std::cout << positives << ' ' << negatives << '\n';
}
