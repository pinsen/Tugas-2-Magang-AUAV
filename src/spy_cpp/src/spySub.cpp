#include "rclcpp/rclcpp.hpp"
#include "std_msgs/msg/int64.hpp"
#include "std_srvs/srv/trigger.hpp"
#define ll int64_t
using namespace std;

class spySub : public rclcpp::Node
{
    public:
        spySub() : Node("spysub")
        {
            sub = this->create_subscription<std_msgs::msg::Int64>("topic", 10,std::bind(&spySub::callback, this, std::placeholders::_1));
            client = this->create_client<std_srvs::srv::Trigger>("land");
            ct=0,nfct=0;
        }
    private:
        void callback(std_msgs::msg::Int64::SharedPtr mess){
            ll cur=mess->data;
            string s=to_string(cur);
            bool ck=true;
            for(int i=0;i<s.length()/2;i++){
                if(s[i]!=s[s.length()-i-1])ck=false;
            }if(ck){
                ct++;
                RCLCPP_INFO(this->get_logger(),"evente palindromik terdeteksi sebanyak: %ld",ct);
                if(ct%67==0)nfct++;
                if(nfct==10){
                    while(!client->wait_for_service(std::chrono::seconds(1))){}
                    auto req = std::make_shared<std_srvs::srv::Trigger::Request>();
                    auto result = client->async_send_request(req);
                    RCLCPP_ERROR(this->get_logger(),"mas NF telah terdeteksi 10x");
                }
            }
        }
        rclcpp::Subscription<std_msgs::msg::Int64>::SharedPtr sub;
        rclcpp::Client<std_srvs::srv::Trigger>::SharedPtr client;
        ll ct,nfct;
};
int main(int argc, char * argv[]){
    rclcpp::init(argc, argv);
    rclcpp::spin(std::make_shared<spySub>());
    rclcpp::shutdown();
    return 0;
}