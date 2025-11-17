from setuptools import find_packages, setup

package_name = 'demo_python_pkg2'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='ps',
    maintainer_email='ps@todo.todo',
    description='TODO: Package description',
    license='TODO: License declaration',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'python_node = demo_python_pkg2.python_node:main',
            'person_node = demo_python_pkg2.person_node:main',
            'writer_node = demo_python_pkg2.writer_node:main',
            'learn_thread = demo_python_pkg2.learn_thread:main',
        ],
    },
)
