#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int64.hpp"
#define ll int64_t
using namespace std::chrono_literals;

class spyPub : public rclcpp::Node{
    public:
        spyPub():Node("spypub"){
            pub =  this->create_publisher<std_msgs::msg::Int64>("topic", 10);
            timer=this->create_wall_timer(420ms,std::bind(&spyPub::callback, this));
            ct=0;
        }
    private:
        void callback(){
            ct++;
            auto mess = std_msgs::msg::Int64();
            mess.data=ct;
            RCLCPP_INFO(this->get_logger(),"Waktu telah berjalan selama: %ld",ct);
            pub->publish(mess);
        }
        rclcpp::Publisher<std_msgs::msg::Int64>::SharedPtr pub;
        rclcpp::TimerBase::SharedPtr timer;
        ll ct;
};
int main(int argc, char * argv[])
{
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<spyPub>());
    rclcpp::shutdown();
    return 0;
}
