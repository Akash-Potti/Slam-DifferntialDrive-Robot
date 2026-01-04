import rclpy
from rclpy.node import Node

from geometry_msgs.msg import Twist
from nav_msgs.msg import Odometry
from geometry_msgs.msg import TransformStamped

from tf2_ros import TransformBroadcaster

import serial
import math
import time


class ArduinoDriver(Node):

    def __init__(self):
        super().__init__("arduino_driver")


        self.declare_parameter("port", "/dev/ttyUSB0")
        self.declare_parameter("baud", 115200)

        self.port = self.get_parameter("port").value
        self.baud = int(self.get_parameter("baud").value)


        time.sleep(5.0)  # allow USB/Arduino reset

        try:
            self.ser = serial.Serial(
                port=self.port,
                baudrate=self.baud,
                timeout=0.01
            )
            time.sleep(2.0) 
            self.ser.reset_input_buffer()
            self.get_logger().info(
                f"Serial connected: {self.port} @ {self.baud}"
            )
        except serial.SerialException as e:
            self.get_logger().fatal(f"Failed to open serial port: {e}")
            raise


        self.cmd_sub = self.create_subscription(
            Twist,
            "cmd_vel",
            self.cmd_vel_callback,
            10
        )

        self.odom_pub = self.create_publisher(
            Odometry,
            "odom",
            10
        )

        self.tf_broadcaster = TransformBroadcaster(self)

        self.timer = self.create_timer(
            0.02,   # 50 Hz
            self.update
        )


        self.x = 0.0
        self.y = 0.0
        self.theta = 0.0

        # Robot parameters
        self.wheel_radius = 0.035   # meters
        self.wheel_sep = 0.180  # meters


    def cmd_vel_callback(self, msg: Twist):
        v = msg.linear.x
        w = msg.angular.z

        wl = (v - w * self.wheel_sep / 2.0) / self.wheel_radius
        wr = (v + w * self.wheel_sep / 2.0) / self.wheel_radius

        try:
            cmd = f"V {wl:.3f} {wr:.3f}\n"
            self.ser.write(cmd.encode())
        except serial.SerialException as e:
            self.get_logger().error(f"Serial write failed: {e}")


    def update(self):
        try:
            line = self.ser.readline().decode(errors="ignore").strip()
        except serial.SerialException as e:
            self.get_logger().error(f"Serial read failed: {e}")
            return

        if not line:
            return

        self.get_logger().info(f"Arduino: {line}")

        # Accept ONLY odometry lines
        if not line.startswith("D"):
            return

        try:
            _, x, y, th, v, w = line.split()
            self.x = float(x)
            self.y = float(y)
            self.theta = float(th)
            v = float(v)
            w = float(w)
        except ValueError:
            self.get_logger().warn(f"Malformed serial data: {line}")
            return

        now = self.get_clock().now()
        self.publish_odom(now, v, w)


    def publish_odom(self, stamp, v, w):
        odom = Odometry()
        odom.header.stamp = stamp.to_msg()
        odom.header.frame_id = "odom"
        odom.child_frame_id = "base_link"

        odom.pose.pose.position.x = self.x
        odom.pose.pose.position.y = self.y
        odom.pose.pose.position.z = 0.0

        odom.pose.pose.orientation.x = 0.0
        odom.pose.pose.orientation.y = 0.0
        odom.pose.pose.orientation.z = math.sin(self.theta / 2.0)
        odom.pose.pose.orientation.w = math.cos(self.theta / 2.0)

        odom.twist.twist.linear.x = v
        odom.twist.twist.angular.z = w

        self.odom_pub.publish(odom)

        tf = TransformStamped()
        tf.header.stamp = odom.header.stamp
        tf.header.frame_id = "odom"
        tf.child_frame_id = "base_link"

        tf.transform.translation.x = self.x
        tf.transform.translation.y = self.y
        tf.transform.translation.z = 0.0
        tf.transform.rotation = odom.pose.pose.orientation

        self.tf_broadcaster.sendTransform(tf)



def main():
    rclpy.init()
    node = ArduinoDriver()
    rclpy.spin(node)
    node.destroy_node()
    rclpy.shutdown()


if __name__ == "__main__":
    main()
