#include <exception>
#include <filesystem>
#include <iostream>
#include <regex>
#include <stddef.h>
#include <string>
#include <vector>

std::string replaceText(std::string name, const std::string& search, const std::string& replacement) {
    size_t i = 0;
    while ((i = name.find(search, i)) != std::string::npos){
        name.replace(i, search.size(), replacement);
        i += replacement.size();
    }

    return name;
}

std::string makePattern(const std::string& search, bool keepSuffix) {
    std::string pattern;
    size_t length = search.size();
    if (keepSuffix){
        pattern = '^';
        while (length > 0 && search[length - 1] == '*'){
            --length;
        }
    }

    const std::string special = R"(\^$|()[]{}+?)";
    for (size_t i = 0; i < length; ++i){
        char symbol = search[i];
        if (symbol == '*'){
            pattern += ".*";
        }
        else {
            if (special.find(symbol) != std::string::npos){
                pattern += '\\';
            }

            pattern += symbol;
        }
    }

    if (keepSuffix){
        pattern += "(.*)$";
    }

    return pattern;
}

int main(int argc, char* argv[]) {
    const bool usePattern = argc == 5 && std::string(argv[2]) == "-r";
    if (argc != 4 && !usePattern){
        std::cerr << "Expected directory, optional -r, search and replacement arguments\n";
        return 1;
    }

    const std::filesystem::path directory = argv[1];
    const std::string search = argv[usePattern ? 3 : 2];
    const std::string replacement = argv[usePattern ? 4 : 3];
    if (search.empty()){
        std::cerr << "Search pattern is empty\n";
        return 1;
    }

    try {
        std::regex pattern;
        std::string format;
        if (usePattern){
            bool keepSuffix = search.back() == '*';
            pattern = std::regex(makePattern(search, keepSuffix));
            format = replaceText(replacement, "$", "$$");
            if (keepSuffix){
                format += "$1";
            }
        }

        std::vector<std::filesystem::path> files;
        for (const auto& entry : std::filesystem::recursive_directory_iterator(directory)){
            if (std::filesystem::is_regular_file(entry.symlink_status())){
                files.push_back(entry.path());
            }
        }

        for (const auto& source : files){
            const auto name = source.filename().string();
            const auto newName = usePattern ? std::regex_replace(name, pattern, format)
                                            : replaceText(name, search, replacement);
            if (newName == name){
                continue;
            }

            const std::filesystem::path filename = newName;
            if (newName.empty() || filename != filename.filename() || filename == "." || filename == ".."){
                std::cerr << "Invalid destination name for " << source << '\n';
                return 1;
            }

            auto target = source.parent_path() / filename;
            if (std::filesystem::exists(std::filesystem::symlink_status(target))){
                std::cerr << "Destination already exists: " << target << '\n';
                return 1;
            }

            std::filesystem::rename(source, target);
        }
    }
    catch (const std::exception& error){
        std::cerr << error.what() << '\n';
        return 1;
    }
}
