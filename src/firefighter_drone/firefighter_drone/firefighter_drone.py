import rclpy
from rclpy.node import Node
from geometry_msgs.msg import Twist
from turtlesim.msg import Pose
import math

class FirefighterDrone(Node):
    def __init__(self):
        super().__init__('firefighter_drone')

        self.cmd_pub = self.create_publisher(Twist, '/turtle1/cmd_vel', 10)
        self.pose_sub = self.create_subscription(
            Pose,
            '/turtle1/pose',
            self.pose_callback,
            10
        )

        self.pose = None
        self.timer = self.create_timer(0.1, self.control_loop)

        self.targets = [
            (8.0, 8.0),
            (2.0, 9.0),
            (9.0, 3.0),
            (5.0, 5.0),
            (1.5, 3.5)
        ]
        self.current_target = 0

    def pose_callback(self, msg):
        self.pose = msg

    def control_loop(self):
        if self.pose is None:
            return

        if self.current_target >= len(self.targets):
            self.cmd_pub.publish(Twist())
            return

        target_x, target_y = self.targets[self.current_target]

        dx = target_x - self.pose.x
        dy = target_y - self.pose.y
        distance = math.sqrt(dx*dx + dy*dy)

        angle_to_target = math.atan2(dy, dx)
        angle_error = angle_to_target - self.pose.theta
        angle_error = math.atan2(math.sin(angle_error), math.cos(angle_error))

        cmd = Twist()

        if distance < 0.15:
            self.current_target += 1
        else:
            cmd.linear.x = 1.5 * distance
            cmd.angular.z = 4.0 * angle_error

        self.cmd_pub.publish(cmd)


def main():
    rclpy.init()
    node = FirefighterDrone()
    rclpy.spin(node)
    rclpy.shutdown()


if __name__ == '__main__':
    main()

