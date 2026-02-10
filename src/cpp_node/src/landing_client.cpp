#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"

using namespace std::chrono_literals;

class LandingClient : public rclcpp::Node
{
public:
    LandingClient() : Node("landing_client")
    {
        client_ = this->create_client<std_srvs::srv::Trigger>("land_drone");

        timer_ = this->create_wall_timer(
            5s,
            std::bind(&LandingClient::send_request, this));
    }

private:
    void send_request()
    {
        if (!client_->wait_for_service(1s)) {
            RCLCPP_WARN(this->get_logger(), "Service not available...");
            return;
        }

        auto request = std::make_shared<std_srvs::srv::Trigger::Request>();

        auto future = client_->async_send_request(request);

        RCLCPP_INFO(this->get_logger(), "Requesting landing...");
    }

    rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr client_;
    rclcpp::TimerBase::SharedPtr timer_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<LandingClient>());
    rclcpp::shutdown();
    return 0;
}

