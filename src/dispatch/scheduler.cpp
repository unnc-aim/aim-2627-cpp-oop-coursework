#include "dispatch/scheduler.hpp"
#include <stdexcept>

namespace dispatch {

Scheduler::Scheduler(warehouse::Inventory& inventory, std::unique_ptr<DispatchPolicy> policy, audit::Trace& trace)
    : inventory_(inventory), policy_(std::move(policy)), trace_(trace) {}

DispatchDecision Scheduler::submit(const warehouse::Order& order) {
    if (order.quantity <= 0) {
        return {false, order.id, "", "invalid quantity"};
    }
    
    auto candidates = inventory_.available_for(order);
    if (candidates.empty()) {
        return {false, order.id, "", "no candidates"};
    }

    auto selected_station_id_opt = policy_->select(order, candidates);
    if (!selected_station_id_opt.has_value()) {
         return {false, order.id, "", "policy selected none"};
    }
    std::string station_id = selected_station_id_opt.value();

    if (!inventory_.reserve(order, station_id)) {
         return {false, order.id, "", "reserve failed"};
    }

    // 写入审计轨迹
    trace_.append("DISPATCH " + order.id + " " + station_id);

    return {true, order.id, station_id, ""};
}

std::vector<DispatchDecision> Scheduler::submit_all(const std::vector<warehouse::Order>& orders) {
    std::vector<DispatchDecision> results;
    for (const auto& order : orders) {
        results.push_back(submit(order));
    }
    return results;
}

bool Scheduler::complete(const std::string& station_id, const std::string& order_id, std::string& failure_reason) {
    if (inventory_.finish(station_id, order_id)) {
        trace_.append("COMPLETE " + order_id + " " + station_id);
        failure_reason.clear();
        return true;
    } else {
        failure_reason = "complete failed";
        return false;
    }
}

const warehouse::Inventory& Scheduler::inventory() const {
    return inventory_;
}

const audit::Trace& Scheduler::trace() const {
    return trace_;
}

} // namespace dispatch