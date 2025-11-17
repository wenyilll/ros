import rclpy
from rclpy.node import Node

class PersonNode(Node):
    def __init__(self,node_name:str ,name_value: str,age_value: int):
        super().__init__(node_name)
        self.name=name_value
        self.age=age_value

    def eat(self,food_name: str):
        self.get_logger().info("I am eating")
        print(f"{self.name} is eating {food_name}")



def main(args=None):
    rclpy.init()
    rclpy.spin(node)
    node=Node('python_node')
    node.eat('鱼香肉丝')
    rclpy.shutdown()
    node.destroy_node()