#include "rclcpp/rclcpp.hpp"
#include "geometry_msgs/msg/twist.hpp"
#include <chrono>
#include "turtlesim/msg/pose.hpp"

using namespace std::chrono_literals; //使用命名空间，方便使用时间单位hh1


class TurtleControlNode : public rclcpp::Node  //继承rclcpp::Node类
{

private:
    rclcpp::Publisher<geometry_msgs::msg::Twist>::SharedPtr publisher_; //发布者的智能指针
    rclcpp::Subscription<turtlesim::msg::Pose>::SharedPtr subscriber_; //订阅者的智能指针
    double target_x_{1.0};
    double target_y_{1.0};
    double k_{1.0}; //比例增益
    double max_speed_{3.0}; //最大速度h
    

public:
    explicit TurtleControlNode(const std::string& node_name) : Node(node_name)//explicit关键字防止隐式转换 
    {
        publisher_ = this->create_publisher<geometry_msgs::msg::Twist>("turtle1/cmd_vel",10); //发布消息
        subscriber_= this->create_subscription<turtlesim::msg::Pose>("turtle1/pose",10,std::bind(&TurtleControlNode::on_pose_received,this,std::placeholders::_1)); //订阅消息
        // timer_ = this->create_wall_timer(1000ms,std::bind(&TurtleControlNode::timer_callback,this)); //创建定时器，每隔1秒调用一次回调
    }         
    
    void on_pose_received(const turtlesim::msg::Pose::SharedPtr pose)// 参数：收到数据的共享指针
    {

        

        //1.获取当前的位置
        auto current_x = pose->x;
        auto current_y = pose->y;
        
        //2.计算当前海龟位置与目标点的距离差和角度差
        auto distance = std::sqrt(
        std::pow(current_x - target_x_,2) + 
        std::pow(current_y - target_y_,2)
    );
        auto angle = std::atan2(target_y_ - current_y,target_x_ - current_x) - pose->theta;
        auto msg = geometry_msgs::msg::Twist();
        //3.控制策略
        if(distance>0.1)
        {
            if(fabs(angle)>0.2)
            {
                msg.angular.z = fabs(angle);
            }
            else{
                msg.linear.x = k_ * distance;
            }

        }

        //4.限制速度最大值
        if(msg.linear.x>max_speed_)
        {
            msg.linear.x = max_speed_;
        }

        RCLCPP_INFO(get_logger(),"当前:x=%.2f,y=%.2f,目标:x=%.2f,y=%.2f 距离差:%.2f 角度差:%.2f",current_x,current_y,target_x_,target_y_,distance,angle);



        // msg.linear.x = 1.0;
        // msg.angular.z = 1.0;
        publisher_->publish(msg);//发布消息
    }
};

int main(int argc, char* argv[])
{
    rclcpp::init(argc, argv); //初始化ROS2客户端库
    auto node = std::make_shared<TurtleControlNode>("turtle_control"); //创建节点对象的智能指针
    rclcpp::spin(node); //进入循环等待回调函数被触发
    rclcpp::shutdown(); //关闭ROS2客户端库
    return 0;
}