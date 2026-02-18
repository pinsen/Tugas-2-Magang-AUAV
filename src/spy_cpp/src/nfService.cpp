#include "rclcpp/rclcpp.hpp"
#include "std_srvs/srv/trigger.hpp"

class nfService : public rclcpp::Node
{
    public:
        nfService() : Node("nfservice")
        {
            ser =this->create_service<std_srvs::srv::Trigger>("land",std::bind(&nfService::callback,this,std::placeholders::_1,std::placeholders::_2));
        }

    private:
        void callback(std::shared_ptr<std_srvs::srv::Trigger::Request>req,std::shared_ptr<std_srvs::srv::Trigger::Response>res)
        {
            RCLCPP_ERROR(this->get_logger(),"Drone mulai mendarat");
            res->success=true;
            res->message="Drone berhasil mendarat.";
        }
        rclcpp::Service<std_srvs::srv::Trigger>::SharedPtr ser;
};

int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<nfService>());
    rclcpp::shutdown();
    return 0;
}