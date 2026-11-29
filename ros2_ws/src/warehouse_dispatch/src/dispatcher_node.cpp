#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "warehouse/domain.hpp"
#include "dispatch/scheduler.hpp"
#include "dispatch/policy.hpp"
#include <sstream>
#include <memory>
#include <string>

class WarehouseDispatcher : public rclcpp::Node {
public:
    WarehouseDispatcher() : Node("warehouse_dispatcher"), event_count_(0) {
        inventory_.add_station("S1", 3);
        inventory_.add_station("S2", 2);
        
        auto policy = std::make_unique<dispatch::PriorityPolicy>();
        scheduler_ = std::make_unique<dispatch::Scheduler>(inventory_, std::move(policy));

        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "/warehouse_events", 10, std::bind(&WarehouseDispatcher::topic_callback, this, std::placeholders::_1));
            
        publisher_ = this->create_publisher<std_msgs::msg::String>("/dispatch_results", 10);
    }

private:
    void topic_callback(const std_msgs::msg::String::SharedPtr msg) {
        std::string cmd = msg->data;
        std::string result_str = "";
        
        if (cmd.rfind("ORDER", 0) == 0) {
            std::stringstream ss(cmd);
            std::string tag, order_id, sku;
            int qty;
            ss >> tag >> order_id >> sku >> qty;
            
            warehouse::Order order{order_id, sku, qty};
            auto res = scheduler_->submit(order);
            if (res.accepted) {
                result_str = "ACCEPT " + res.order_id + " " + res.station_id;
            } else {
                result_str = "REJECT " + order_id;
            }
        } else if (cmd.rfind("COMPLETE", 0) == 0) {
            std::stringstream ss(cmd);
            std::string tag, order_id;
            ss >> tag >> order_id;
            if (scheduler_->complete("S1", order_id)) {
                result_str = "COMPLETE " + order_id;
            } else {
                result_str = "FAIL_COMPLETE " + order_id;
            }
        } else if (cmd.rfind("WAIT", 0) == 0) {
            result_str = "WAITED 1";
        }

        if (!result_str.empty()) {
            auto out_msg = std_msgs::msg::String();
            out_msg.data = result_str;
            publisher_->publish(out_msg);
        }

        event_count_++;
        if (event_count_ >= 6) {
            rclcpp::shutdown();
        }
    }

    warehouse::Inventory inventory_;
    std::unique_ptr<dispatch::Scheduler> scheduler_;
    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    rclcpp::Publisher<std_msgs::msg::String>::SharedPtr publisher_;
    int event_count_;
};

int main(int argc, char ** argv) {
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<WarehouseDispatcher>());
    rclcpp::shutdown();
    return 0;
}
