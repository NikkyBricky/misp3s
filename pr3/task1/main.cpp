#include <iostream>
#include <stack>
#include <string>

struct OpeningBracket {
    char expectedClosing;
    std::string::size_type position;
};

int main() {
    std::string line;
    std::getline(std::cin, line);

    std::stack<OpeningBracket> openings;
    for (std::string::size_type i = 0; i < line.size(); ++i){
        switch (line[i]){
            case '(':
                openings.push({')', i + 1});
                break;
            case '[':
                openings.push({']', i + 1});
                break;
            case '{':
                openings.push({'}', i + 1});
                break;
            case ')':
            case ']':
            case '}':
                if (openings.empty() || openings.top().expectedClosing != line[i]){
                    std::cout << i + 1 << '\n';
                    return 0;
                }

                openings.pop();
                break;
        }
    }

    if (openings.empty()){
        std::cout << "Success\n";
        return 0;
    }

    while (openings.size() > 1){
        openings.pop();
    }

    std::cout << openings.top().position << '\n';
}
