#include "secret_handshake.h"
#include <unordered_map>
#include <algorithm>
#include <iostream>

namespace secret_handshake {

    std::vector<std::string> commands(int number) {
        std::string binary_string = to_binary(number).to_string();
        std::cout << "Binary string: " << binary_string << std::endl;
        std::vector<std::string> output{};
        std::unordered_map<int, std::string> codes{
            {1, "wink"},
            {2, "double blink"},
            {3, "close your eyes"},
            {4, "jump"}
        };

        size_t i{0};
        while (binary_string.size() > 0){
            auto a = binary_string.back();
            binary_string.pop_back();
            switch (a)
            {
            case '1':
                i++;
                if (i <= 4) {
                    output.push_back(codes[i]);
                }
                if (i == 5) {
                    std::reverse(output.begin(), output.end());
                }
                break;
            
            case '0':
                i++;
                break;

            default:
                break;
            }
        }
        return output;
    }

    std::bitset<5> to_binary(int number)
    {
        std::bitset<5> bin(number);
        return bin;
    }

}  // namespace secret_handshake