#include "app/application.hpp"
#include "app/contracts.hpp"
#include <iostream>
#include "warehouse/domain.hpp"
#include "dispatch/scheduler.hpp"
#include "dispatch/policy.hpp"
#include "audit/trace.hpp"

namespace app {

int run() {
    std::cout << "Starting Core Demo: " << version << std::endl;
    // 这里可以留空，或者你自己随便打印点东西测试
    return 0;
}

int print_trace(int argc, char** argv) {
    std::cout << "Print trace function called" << std::endl;
    return 0;
}

} // namespace app