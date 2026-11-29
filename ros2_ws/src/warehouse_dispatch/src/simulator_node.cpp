#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include <chrono>
#include <vector>
#include <string>

class WarehouseSimulator : public rclcpp::Node {
public:
    WarehouseSimulator() : Node("warehouse_simulator"), count_(0) {
        publisher_ = this->create_publisher<std_msgs::msg::String>("/warehouse_events", 10);
        timer_ = this->create_wall_timer(
            std::chrono::milliseconds(300),
            std::bind(&WarehouseSimulator::timer_callback, this));
        
        events_ = {
            "ORDER 01 SKU-A 1",
            "ORDER 02 SKU-A 1",
            "ORDER 03 SKU-A 2",
            "COMPLETE 01",
            "ORDER 04 SKU-A 3",
            "WAIT 1"
        };
    }

private:
    void timer_callback() {
        if (count_ < events_.size()) {
            auto message = std_msgs::msg::String();
            message.data = events_[count_];
            publisher_->publish(message);
            count_++;
        } else {
            rclcpp::shutdown();
        }
    }
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    rclcpp::TimerBase::SharedPtr timer_;
    size_t count_;
    std::vector<std::string> events_;
};

int main(int argc, char ** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WarehouseSimulator>());
    rclcpp::shutdown();
    return 0;
}
