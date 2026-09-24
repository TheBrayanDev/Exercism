#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iterator>
#include <unordered_map>
#include <algorithm>

std::vector<std::string> process_logs(std::vector<std::string> logs){
    auto temp{""};
    std::unordered_map<std::string, int> count{};

    for (auto log : logs){
        std::istringstream iss(log);
        std::vector<std::string>words(( std::istream_iterator<std::string>(iss)), 
                                        std::istream_iterator<std::string>());

        count[words.at(2)]++; //! if find() returns end() it wasn't found
    }

    for( const auto& [key, value] : count){
        std::cout << key + " -> " << value << std::endl;
    }

    auto max_ip = std::max_element(
        count.begin(), 
        count.end(),
        [](const auto& p1, const auto& p2) { //! Lambda comparator
            return p1.second < p2.second; // Compare the values (second element of pair)
        }
    );

    auto ip = max_ip->first;

    std::vector<std::string> ips{ip};
    return ips;
}

int main(){
    auto logs_de_entrada = std::vector<std::string>{
                            "2026-09-15 10:00:00 192.168.1.1 LOGIN_SUCCESS",
                            "2026-09-15 10:00:10 192.168.1.1 UPLOAD_FILE",
                            "2026-09-15 10:03:00 192.168.1.1 DOWNLOAD_FILE",
                            "2026-09-15 10:03:05 192.168.1.1 LOGOUT",

                            "2026-09-15 10:01:00 10.0.0.5 LOGIN_FAILED",
                            "2026-09-15 10:01:30 10.0.0.5 LOGIN_FAILED",
                            "2026-09-15 10:02:00 10.0.0.5 LOGIN_FAILED",
                            "2026-09-15 10:02:15 10.0.0.5 LOGIN_FAILED",
                            "2026-09-15 10:02:45 10.0.0.5 LOGIN_FAILED",
                            "2026-09-15 10:02:55 10.0.0.5 LOGIN_FAILED", 

                            "2026-09-15 10:05:00 172.16.0.2 LOGIN_FAILED",
                            "2026-09-15 10:10:00 172.16.0.2 LOGIN_FAILED",
                            "2026-09-15 10:15:00 172.16.0.2 LOGIN_FAILED",
                            "2026-09-15 10:20:00 172.16.0.2 LOGIN_FAILED",
                            "2026-09-15 10:25:00 172.16.0.2 LOGIN_FAILED",
                            "2026-09-15 10:30:00 172.16.0.2 LOGIN_FAILED"};

    auto result = process_logs(logs_de_entrada);

    for (auto& c : result){
        std::cout << c << std::endl;
    }
}