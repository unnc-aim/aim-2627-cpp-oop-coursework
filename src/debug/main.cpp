#include <iostream>
#include <string>
#include <vector>

class Station {
public:
    std::string id;
    int stock;
    bool busy;
};

class MockScheduler {
private:
    std::vector<Station> stations;
public:
    MockScheduler() {
        stations.push_back({"S1", 3, false});
        stations.push_back({"S2", 5, false});
    }

    // 修复后的 submit 函数
    void submit(const std::string& order_id, int qty, std::string& out_str) {
        for (auto& st : stations) {
            if (!st.busy) {
                // 【核心修复】：先检查库存是否充足，再扣减！防止负库存！
                if (st.stock >= qty) {
                    st.stock -= qty;
                    st.busy = true;
                    out_str = st.id; // 记录分配给的站点
                    return;
                } else {
                    // 库存不足，直接跳过，绝对不扣减！
                    continue; 
                }
            }
        }
        // 如果所有站点都不满足条件，返回拒绝
        out_str = "REJECT";
    }
    
    int getStock(const std::string& id) {
        for (auto& s : stations) if (s.id == id) return s.stock;
        return -1;
    }
    
    void complete(const std::string& id) {
        for (auto& s : stations) if (s.id == id) s.busy = false;
    }
};

int main() {
    MockScheduler sch;
    std::string alloc1, alloc2, alloc3;

    // 1. 提交 01 (数量 2): S1 接受
    sch.submit("01", 2, alloc1); 
    
    // 2. 提交 02 (数量 6): S1 busy, S2 库存 5 < 6, 必须拒绝
    sch.submit("02", 6, alloc2); 
    
    // 3. 完成 01: S1 回到 idle
    sch.complete("S1");
    
    // 4. 提交 03 (数量 1): S1 idle 且库存 1 >= 1, 接受
    sch.submit("03", 1, alloc3); 

    // 严格按照题目要求输出这 5 个字段：
    // 字段1: 01分配给的站点 (S1)
    // 字段2: 02是否接受 (no)
    // 字段3: 02拒绝后S2的剩余库存 (5)
    // 字段4: 03是否接受 (yes)
    // 字段5: S1最终库存 (0)
    
    std::cout << alloc1 << " "; // 输出 S1
    std::cout << (alloc2 == "REJECT" ? "no" : "yes") << " "; // 输出 no
    std::cout << sch.getStock("S2") << " "; // 输出 5 (没被扣减)
    std::cout << (alloc3 == "S1" ? "yes" : "no") << " "; // 输出 yes
    std::cout << sch.getStock("S1") << std::endl; // 输出 0

    return 0;
}
