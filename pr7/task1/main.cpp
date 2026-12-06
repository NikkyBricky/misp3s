#include "time_meter.h"

#include <algorithm>
#include <cstddef>
#include <functional>
#include <iostream>
#include <vector>

double measureTime(const std::function<void(std::vector<int>&)>& operation, std::vector<int>& values) {
    TimeMeter timer(2);
    timer.setTimeStamp(0);
    operation(values);
    timer.setTimeStamp(1);
    return timer.getSDiff(0, 1);
}

void transformValues(std::vector<int>& values, const std::function<int(int)>& operation) {
    std::transform(values.begin(), values.end(), values.begin(), operation);
}

void printResult(const char* label, double seconds, const std::vector<int>& values) {
    std::cout << label << ": " << seconds << " s\n";
    for (std::size_t i = 0; i < values.size(); ++i){
        if (i != 0){
            std::cout << ' ';
        }

        std::cout << values[i];
    }

    std::cout << '\n';
}

int main() {
    const std::vector<int> values{1, 2, -3, 4, 0};
    using std::placeholders::_1;
    std::function<int(int)> square = std::bind(std::multiplies<int>{}, _1, _1);

    auto lambdaOperation = [&square](std::vector<int>& numbers){
        transformValues(numbers, square);
    };
    auto boundOperation = std::bind(transformValues, _1, square);

    auto lambdaValues = values;
    double lambdaTime = measureTime(lambdaOperation, lambdaValues);
    printResult("Lambda", lambdaTime, lambdaValues);

    auto boundValues = values;
    double boundTime = measureTime(boundOperation, boundValues);
    printResult("std::bind", boundTime, boundValues);
}
