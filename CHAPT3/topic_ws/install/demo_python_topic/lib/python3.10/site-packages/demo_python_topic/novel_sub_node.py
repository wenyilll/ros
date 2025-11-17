import espeakng
import rclpy
from rclpy.node import Node
from example_interfaces.msg import String
from queue import Queue 
import threading
import time



class NovelPubNode(Node):
    def __init__(self,node_name):
        super().__init__(node_name)
        self.get_logger().info(f'{node_name}节点启动')
        self.novel_subscriber=self.create_subscription(String,'novel',self.novel_callback,10)##类型 名字 回调函数 qos队列深度
        self.novels_queue_ = Queue()#创建队列
        self.speech_thread_=threading.Thread(target=self.speake_thread)

        #python的线程需要自己启动
        self.speech_thread_.start()#启动线程

    def novel_callback(self,msg):
        self.novels_queue_.put(msg.data)#放入构造函数里的队列


    def speake_thread(self):
        speaker = espeakng.Speaker()
        speaker.voice = 'zh'

        while rclpy.ok(): #检测当前ROS2上下文是否ok
            if self.novels_queue_.qsize() > 0:
                text = self.novels_queue_.get()#获取队列内容
                self.get_logger().info(f'朗读:{text}')
                speaker.say(text)#朗读内容
                speaker.wait()#等待朗读完成
            else:
                #让当前线程休眠1秒，避免忙等待
                time.sleep(1)


def main():
    rclpy.init()
    node = NovelPubNode('novel_pub_node')
    rclpy.spin(node)
    rclpy.shutdown()