#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/string.hpp"
#include "std_srvs/srv/trigger.hpp"

class SubscriberNode : public rclcpp::Node
{
public:
    SubscriberNode() : Node("subscriber_node"),
                       palindrome_count_(0),
                       nf_appearance_(0)
    {
        subscription_ = this->create_subscription<std_msgs::msg::String>(
            "chatter",
            10,
            std::bind(&SubscriberNode::topic_callback, this, std::placeholders::_1));

        client_ = this->create_client<std_srvs::srv::Trigger>("land_drone");
    }

private:
    bool is_palindrome(const std::string &str)
    {
        std::string reversed(str.rbegin(), str.rend());
        return str == reversed;
    }

    void topic_callback(const std_msgs::msg::String::SharedPtr msg)
    {
        std::string text = msg->data;

        if (is_palindrome(text))
        {
            palindrome_count_++;
            RCLCPP_INFO(this->get_logger(), "Palindrome detected! count=%d", palindrome_count_);

            if (palindrome_count_ % 67 == 0)
            {
                nf_appearance_++;
                RCLCPP_WARN(this->get_logger(), "Mas NF appeared! total=%d", nf_appearance_);

                if (nf_appearance_ >= 10)
                {
                    call_landing_service();
                }
            }
        }
    }

    void call_landing_service()
    {
        if (!client_->wait_for_service(std::chrono::seconds(1)))
        {
            RCLCPP_ERROR(this->get_logger(), "Landing service not available");
            return;
        }

        auto request = std::make_shared<std_srvs::srv::Trigger::Request>();
        client_->async_send_request(request);

        RCLCPP_ERROR(this->get_logger(), "DRONE LANDING TRIGGERED");
    }

    rclcpp::Subscription<std_msgs::msg::String>::SharedPtr subscription_;
    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr client_;

    int palindrome_count_;
    int nf_appearance_;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<SubscriberNode>());
    rclcpp::shutdown();
    return 0;
}

