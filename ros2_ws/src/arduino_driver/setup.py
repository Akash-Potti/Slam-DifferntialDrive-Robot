from setuptools import setup

package_name = 'arduino_driver'

setup(
    name=package_name,
    version='0.0.1',
    packages=[package_name],
    data_files=[
        ('share/ament_index/resource_index/packages',
            ['resource/' + package_name]),
        ('share/' + package_name, ['package.xml']),
        ('share/' + package_name + '/launch',
            ['launch/arduino_driver.launch.py']),
    ],
    install_requires=['setuptools', 'pyserial'],
    zip_safe=True,
    maintainer='robot',
    description='Arduino motor and encoder driver',
    entry_points={
        'console_scripts': [
            'arduino_driver_node = arduino_driver.arduino_driver_node:main',
        ],
    },
)
