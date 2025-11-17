#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"

using namespace std::chrono_literals; //使用命名空间，方便使用时间单位


class TurtleCircleNode : public rclcpp::Node  //继承rclcpp::Node类
{

private:
    rclcpp::TimerBase::SharedPtr timer_; //创建共享指针类型 的定时器
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_; //发布者的智能指针
    

public:
    explicit TurtleCircleNode(const std::string& node_name) : Node(node_name)//explicit关键字防止隐式转换 
    {
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("turtle1/cmd_vel",10); //发布消息
        timer_ = this->create_wall_timer(1000ms,std::bind(&TurtleCircleNode::timer_callback,this)); //创建定时器，每隔1秒调用一次回调
    }         
    
    void timer_callback()
    {
        auto msg = geometry_msgs::msg::Twist();
        msg.linear.x = 1.0;
        msg.angular.z = 1.0;
        publisher_->publish(msg);//发布消息
    }
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv); //初始化ROS2客户端库
    auto node = std::make_shared<TurtleCircleNode>("turtle_circle"); //创建节点对象的智能指针
    rclcpp::spin(node); //进入循环等待回调函数被触发
    rclcpp::shutdown(); //关闭ROS2客户端库
    return 0;
}