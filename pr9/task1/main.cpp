#include <cmath>
#include <iostream>
#include <optional>
#include <sstream>
#include <stddef.h>
#include <tuple>
#include <variant>

using Roots = std::variant<std::monostate, double, std::tuple<double, double>>;

Roots solveQuadratic(double a, double b, double c) {
    double discriminant = b * b - 4 * a * c;
    if (discriminant < 0){
        return std::monostate{};
    }

    if (discriminant == 0){
        return -b / (2 * a);
    }

    double root = std::sqrt(discriminant);
    return std::tuple{(-b - root) / (2 * a), (-b + root) / (2 * a)};
}

struct PrintRoots {
    void operator()(std::monostate) const {
        std::cout << "No real roots\n";
    }

    void operator()(double root) const {
        std::cout << root << '\n';
    }

    void operator()(const std::tuple<double, double>& roots) const {
        const auto& [first, second] = roots;
        std::cout << first << ' ' << second << '\n';
    }
};

std::optional<double> parseArguments(int argc, char* argv[]) {
    if (argc < 2){
        return std::nullopt;
    }

    double sum = 0;
    const auto count = static_cast<size_t>(argc);
    for (size_t i = 1; i < count; ++i){
        std::istringstream argument(argv[i]);
        double value;
        if (!(argument >> value) || !(argument >> std::ws).eof()){
            return std::nullopt;
        }

        sum += value;
    }

    return sum;
}

int main(int argc, char* argv[]) {
    std::visit(PrintRoots{}, solveQuadratic(1, 0, 1));
    std::visit(PrintRoots{}, solveQuadratic(1, -4, 4));
    std::visit(PrintRoots{}, solveQuadratic(1, -5, 6));

    auto sum = parseArguments(argc, argv);
    if (sum){
        std::cout << "Sum: " << *sum << '\n';
    }
    else {
        std::cout << "No sum\n";
    }
}
