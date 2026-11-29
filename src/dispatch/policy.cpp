#include "dispatch/policy.hpp"
#include <algorithm>

namespace dispatch {

// 策略一：优先选择字典序靠前的（因为传入的 candidates 已经按字典序排好了）
class PriorityPolicy : public DispatchPolicy {
public:
    std::string name() const override { return "priority"; }
    
    std::optional<std::string> select(
        const warehouse::Order& order,
        const std::vector<warehouse::PickStation>& candidates) const override {
        if (candidates.empty()) return std::nullopt;
        return candidates.front().id; 
    }
};

// 策略二：优先选择库存最多的，库存相同选字典序小的
class StockPolicy : public DispatchPolicy {
public:
    std::string name() const override { return "stock"; }
    
    std::optional<std::string> select(
        const warehouse::Order& order,
        const std::vector<warehouse::PickStation>& candidates) const override {
        if (candidates.empty()) return std::nullopt;
        
        const auto* best = &candidates.front();
        for (const auto& candidate : candidates) {
            if (candidate.stock > best->stock) {
                best = &candidate;
            }
        }
        return best->id;
    }
};

std::unique_ptr<DispatchPolicy> make_policy(const std::string& name) {
    if (name == "priority") {
        return std::make_unique<PriorityPolicy>();
    } else if (name == "stock") {
        return std::make_unique<StockPolicy>();
    }
    return nullptr;
}

} // namespace dispatch
