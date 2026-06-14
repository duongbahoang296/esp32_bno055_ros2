from setuptools import find_packages, setup
from glob import glob

package_name = 'imu_tf_broadcaster'

setup(
    name=package_name,
    version='0.0.0',
    packages=find_packages(exclude=['test']),
    data_files=[
        (
            'share/ament_index/resource_index/packages',
            ['resource/' + package_name],
        ),
        (
            'share/' + package_name,
            ['package.xml'],
        ),
        (
            'share/' + package_name + '/launch',
            glob('launch/*.launch.py'),
        ),
    ],
    install_requires=['setuptools'],
    zip_safe=True,
    maintainer='hoang',
    maintainer_email='hoang@todo.todo',
    description='IMU TF Broadcaster',
    license='Apache License 2.0',
    tests_require=['pytest'],
    entry_points={
        'console_scripts': [
            'imu_tf_broadcaster = imu_tf_broadcaster.imu_tf_broadcaster:main',
        ],
    },
)
