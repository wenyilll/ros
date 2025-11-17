import rclpy
from rclpy.node import Node
from demo_python_pkg2.person_node import PersonNode

class writerNode(PersonNode):
    def __init__(self,node_name:str,name:str,age:int,book:str)->None:
        super().__init__(name,age)
        self.book=book
    
    def write(self):
        self.get_logger().info("I am writing")
        print(f"{self.name} is writing {self.book}")
        
    
def main(args=None):
    rclpy.init()
    node=writerNode('python_node', '小鱼', 3,"大卫·科波菲尔")
    node.eat('牛肉面')
    node.write("大卫·科波菲尔")
    rclpy.spin(node)
    rclpy.shutdown(node)
    node.destroy_node()