#include <algorithm>
#include <fstream>
#include <iostream>
#include <string>
#include <utility>
#include <vector>

struct DictionaryEntry {
    std::string word;
    double weight;
    std::vector<std::string> letters;
};

struct Decoding {
    std::string text;
    double weight;
};

std::vector<std::string> splitLetters(const std::string& word) {
    std::vector<std::string> letters;
    for (char symbol : word){
        const auto byte = static_cast<unsigned char>(symbol);
        if (letters.empty() || byte < 128 || byte >= 192){
            letters.push_back("");
        }

        letters.back() += symbol;
    }

    return letters;
}

int main(int argc, char* argv[]) {
    if (argc != 3){
        std::cerr << "Expected sentence and dictionary file arguments\n";
        return 1;
    }

    std::ifstream sentenceFile(argv[1]);
    std::string word;
    if (!(sentenceFile >> word)){
        std::cerr << "Cannot read sentence\n";
        return 1;
    }

    std::ifstream dictionaryFile(argv[2]);
    std::vector<DictionaryEntry> dictionary;
    std::string dictionaryWord;
    while (dictionaryFile >> dictionaryWord){
        double weight;
        if (!(dictionaryFile >> weight)){
            std::cerr << "Cannot read dictionary weight\n";
            return 1;
        }

        dictionary.push_back({dictionaryWord, weight, splitLetters(dictionaryWord)});
    }

    if (dictionaryFile.bad() || !dictionaryFile.eof()){
        std::cerr << "Cannot read dictionary\n";
        return 1;
    }

    std::vector<std::vector<Decoding>> matches;
    do {
        auto letters = splitLetters(word);
        std::vector<Decoding> wordMatches;
        for (const auto& entry : dictionary){
            if (std::is_permutation(letters.begin(), letters.end(), entry.letters.begin(), entry.letters.end())){
                wordMatches.push_back({entry.word, entry.weight});
            }
        }

        if (wordMatches.empty()){
            std::cerr << "No dictionary match for " << word << '\n';
            return 1;
        }

        matches.push_back(std::move(wordMatches));
    } while (sentenceFile >> word);

    std::vector<Decoding> decodings{{"", 0}};
    for (const auto& wordMatches : matches){
        std::vector<Decoding> next;
        for (const auto& prefix : decodings){
            for (const auto& match : wordMatches){
                auto text = prefix.text.empty() ? match.text : prefix.text + ' ' + match.text;
                next.push_back({text, prefix.weight + match.weight});
            }
        }

        decodings = std::move(next);
    }

    std::sort(decodings.begin(), decodings.end(), [](const Decoding& left, const Decoding& right){
        if (left.weight == right.weight){
            return left.text < right.text;
        }

        return left.weight > right.weight;
    });

    for (const auto& decoding : decodings){
        std::cout << decoding.text << '\n';
    }
}
