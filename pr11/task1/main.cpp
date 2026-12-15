#include <algorithm>
#include <cctype>
#include <chrono>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <optional>
#include <stdexcept>
#include <string>

constexpr std::streamoff hashLength = 32;

bool validHash(const std::string& hash) {
    return hash.size() == hashLength && hash.find_first_not_of("0123456789abcdefABCDEF") == std::string::npos;
}

void normalizeHash(std::string& hash) {
    std::transform(hash.begin(), hash.end(), hash.begin(), [](unsigned char digit){
        return static_cast<char>(std::toupper(digit));
    });
}

std::optional<std::string> findValue(const std::filesystem::path& path, const std::string& hash) {
    std::ifstream table(path, std::ios::binary | std::ios::ate);
    table.exceptions(std::ios::badbit);
    std::streamoff first = 0;
    std::streamoff last = table.tellg();
    if (last < 0){
        throw std::runtime_error("Cannot open table: " + path.string());
    }

    while (first < last){
        auto middle = first + (last - first) / 2;
        if (last - first <= hashLength + 1){
            middle = first;
            table.seekg(first);
        }
        else {
            table.seekg(middle - 1);
            table.ignore(last - middle + 1, '\n');
            if (table.tellg() >= last){
                last = middle;
                continue;
            }
        }

        std::string record;
        if (!std::getline(table, record)){
            throw std::runtime_error("Cannot read table: " + path.string());
        }
        if (!record.empty() && record.back() == '\r'){
            record.pop_back();
        }

        auto key = record.substr(0, hashLength);
        if (!validHash(key) || (record.size() > hashLength && record[hashLength] != ' ')){
            throw std::runtime_error("Invalid table record: " + path.string());
        }

        normalizeHash(key);
        if (key == hash){
            return record.size() == hashLength ? std::string{} : record.substr(hashLength + 1);
        }

        if (key > hash){
            last = middle;
            table.clear();
        }
        else if (table.eof()){
            return std::nullopt;
        }
        else {
            first = table.tellg();
        }
    }

    return std::nullopt;
}

int main(int argc, char* argv[]) {
    if (argc != 3){
        std::cerr << "Expected table directory and MD5 hash\n";
        return 1;
    }

    const std::filesystem::path directory = argv[1];
    std::string hash = argv[2];
    if (!validHash(hash)){
        std::cerr << "Expected a 32-digit hexadecimal MD5 hash\n";
        return 1;
    }

    normalizeHash(hash);

    auto start = std::chrono::steady_clock::now();
    std::optional<std::string> result;
    try {
        for (const auto& entry : std::filesystem::directory_iterator(directory)){
            if (!entry.is_regular_file()){
                continue;
            }

            result = findValue(entry.path(), hash);
            if (result){
                break;
            }
        }
    }
    catch (const std::exception& error){
        std::cerr << error.what() << '\n';
        return 1;
    }
    auto elapsed = std::chrono::duration_cast<std::chrono::microseconds>(
        std::chrono::steady_clock::now() - start
    );

    if (result){
        std::cout << '"' << *result << "\"\n";
    }
    else {
        std::cout << "Not found\n";
    }
    std::cout << elapsed.count() << " us\n";
}
