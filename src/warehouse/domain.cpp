#include "warehouse/domain.hpp"
#include <algorithm>
#include <stdexcept>

namespace warehouse {

void Inventory::add_station(const std::string& station_id, int stock) {
    if (stock < 0) {
        throw std::invalid_argument("Stock cannot be negative");
    }
    if (stations_.find(station_id) != stations_.end()) {
        throw std::invalid_argument("Station ID already exists");
    }
    stations_[station_id] = PickStation{station_id, stock, RobotState::idle, ""};
}

std::optional<PickStation> Inventory::station(const std::string& station_id) const {
    auto it = stations_.find(station_id);
    if (it != stations_.end()) {
        return it->second;
    }
    return std::nullopt;
}

std::vector<PickStation> Inventory::stations() const {
    std::vector<PickStation> result;
    for (const auto& pair : stations_) {
        result.push_back(pair.second);
    }
    return result;
}

std::vector<PickStation> Inventory::available_for(const Order& order) const {
    std::vector<PickStation> result;
    for (const auto& pair : stations_) {
        const auto& st = pair.second;
        if (st.robot_state == RobotState::idle && st.stock >= order.quantity) {
            result.push_back(st);
        }
    }
    // std::map 本身遍历就是按 key 字典序升序的，所以不需要额外排序
    return result;
}

bool Inventory::reserve(const Order& order, const std::string& station_id) {
    auto it = stations_.find(station_id);
    if (it == stations_.end()) return false;
    
    auto& st = it->second;
    // 原子性检查
    if (st.robot_state == RobotState::idle && st.stock >= order.quantity) {
        st.stock -= order.quantity;
        st.robot_state = RobotState::busy;
        st.current_order_id = order.id;
        return true;
    }
    return false;
}

bool Inventory::finish(const std::string& station_id, const std::string& order_id) {
    auto it = stations_.find(station_id);
    if (it == stations_.end()) return false;
    
    auto& st = it->second;
    if (st.robot_state == RobotState::busy && st.current_order_id == order_id) {
        st.robot_state = RobotState::idle;
        st.current_order_id = "";
        return true;
    }
    return false;
}

} // namespace warehouse