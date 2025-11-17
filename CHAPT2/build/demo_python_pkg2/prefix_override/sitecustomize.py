import sys
if sys.prefix == '/usr':
    sys.real_prefix = sys.prefix
    sys.prefix = sys.exec_prefix = '/mnt/disk1/zz/ROS/CHAPT2/install/demo_python_pkg2'
