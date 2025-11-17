import rclpy
from rclpy.node import Node
import requests
from example_interfaces.msg import String
from queue import Queue

class NovelPubNode(Node):
    def __init__(self,node_name):
        super().__init__(node_name)
        self.get_logger().info(f'{node_name}节点启动')
        self.novel_publisher_ = self.create_publisher(String, 'novel', 10) ##用于创建一个发布者（Publisher）。
        #'novel'指定了话题名称（Topic Name）,10代表 QoS (Quality of Service) 的队列深度（queue size / history depth）

        self.create_timer(5,self.timer_callback)# 这行代码设置了一个定时器，它会每隔5秒钟自动调用一次 self.timer_callback 这个方法。
        
        self.novels_queue_ = Queue()#创建队列
 

    def timer_callback(self):
        if self.novels_queue_.qsize() > 0:
            line = self.novels_queue_.get()
            msg = String()
            msg.data = line
            self.novel_publisher_.publish(msg)#发布信息
            self.get_logger().info(f'发布了:{msg}')
  

    def download(self, url):
        response = requests.get(url)
        response.encoding = 'utf-8'
        text = response.text

        lines = text.splitlines()
        self.get_logger().info(f'下载:{url},{len(text)}')
        for line in text.splitlines():
            self.novels_queue_.put(line)#将章节内容放入队列



def main():
    rclpy.init()
    node = NovelPubNode('novel_pub_node')
    node.download('http://0.0.0.0:8000/novel1.txt')
    rclpy.spin(node)
    rclpy.shutdown()
    node.destroy_node()