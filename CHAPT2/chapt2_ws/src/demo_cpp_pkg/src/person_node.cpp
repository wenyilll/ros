#include"rclcpp/rclcpp.hpp"

class PersonNode:public rclcpp::Node//继承rclcpp::Node
{
private :
    std::string name_;
    int age_;

public:
    PersonNode(const std::string &node_name,const std::string &name,const int &age)
    :Node(node_name)/*调用父类的构造函数，等同于python中的super().__init__(node_name)*/
    {
        this->name_=name;
        this->age_=age;
    };

    void eat(const std::string &food)
    {
        RCLCPP_INFO(this->get_logger(),"%s is %d eating %s",this->name_.c_str(),this->age_,food.c_str());
    };
};

int main(int argc, char** argv)
{
    rclcpp::init(argc, argv);
    auto person_node=std::make_shared<PersonNode>("person_node","Tom",10);
    person_node->eat("apple");
    rclcpp::spin(person_node);
    rclcpp::shutdown();
    return 0;
}