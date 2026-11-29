#include "app/cli.hpp"
#include <algorithm>
#include <cctype>

namespace app {

std::string normalize_sku(const std::string& sku) {
    std::string result = sku;
    result.erase(result.begin(), std::find_if(result.begin(), result.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    }));
    result.erase(std::find_if(result.rbegin(), result.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base(), result.end());
    std::transform(result.begin(), result.end(), result.begin(), [](unsigned char c) {
        return std::toupper(c);
    });
    return result;
}

bool valid_station_id(const std::string& station_id) {
    return !station_id.empty() && std::all_of(station_id.begin(), station_id.end(), [](unsigned char c) { return !std::isspace(c); });
}

bool valid_order_id(const std::string& order_id) {
    return !order_id.empty() && std::all_of(order_id.begin(), order_id.end(), [](unsigned char c) { return !std::isspace(c); });
}

} // namespace app