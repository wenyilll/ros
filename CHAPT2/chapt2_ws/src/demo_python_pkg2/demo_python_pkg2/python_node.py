import rclpy
from rclpy.node import Node

def main():
    rclpy.init()#初始化rclpy,分配资源
    node=Node("ros2_python_node")#创建节点
    node.get_logger().info("Hello, ROS2!")#打印日志
    rclpy.spin(node)#保持节点运行
    rclpy.shutdown()#释放资源

# if __name__=="__main__":
#     main()
