import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/mnt/disk1/zz/ROS/CHAPT3/topic_ws/install/demo_python_topic'
