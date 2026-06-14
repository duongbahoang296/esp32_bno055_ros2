from launch import LaunchDescription

from launch_ros.actions import Node


def generate_launch_description():

    static_tf = Node(
        package='tf2_ros',
        executable='static_transform_publisher',
        arguments=[
            '0', '0', '0',
            '0', '0', '0',
            'base_link',
            'imu_link'
        ]
    )

    imu_tf = Node(
        package='imu_tf_broadcaster',
        executable='imu_tf_broadcaster',
        output='screen'
    )

    return LaunchDescription([
        static_tf,
        imu_tf
    ])