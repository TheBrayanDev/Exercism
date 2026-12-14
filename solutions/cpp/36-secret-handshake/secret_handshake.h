#pragma once

#include <vector>
#include <string>
#include <bitset>

namespace secret_handshake {

    std::vector<std::string> commands(int number);
    std::bitset<5> to_binary(int number);
}  // namespace secret_handshake
