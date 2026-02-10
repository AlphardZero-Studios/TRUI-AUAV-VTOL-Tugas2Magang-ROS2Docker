#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"

class LandingService : public rclcpp::Node
{
public:
    LandingService() : Node("landing_service")
    {
        service_ = this->create_service<std_srvs::srv::Trigger>(
            "land_drone",
            std::bind(&LandingService::handle_service, this,
                      std::placeholders::_1,
                      std::placeholders::_2));
    }

private:
    void handle_service(
        const std::shared_ptr<std_srvs::srv::Trigger::Request>,
        std::shared_ptr<std_srvs::srv::Trigger::Response> response)
    {
        RCLCPP_INFO(this->get_logger(), "Landing drone...");
        response->success = true;
        response->message = "Drone landed successfully";
    }

    rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr service_;
};

int main(int argc, char **argv)
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<LandingService>());
    rclcpp::shutdown();
    return 0;
}

