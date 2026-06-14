#include <micro_ros_arduino.h>

#include <Wire.h>
#include <Adafruit_BNO055.h>
#include <Adafruit_Sensor.h>

#include <rcl/rcl.h>
#include <rclc/rclc.h>

#include <rmw_microros/rmw_microros.h>

#include <sensor_msgs/msg/imu.h>

#define SDA_PIN 8
#define SCL_PIN 9

//--------------------------------------------------
// BNO055
//--------------------------------------------------

Adafruit_BNO055 bno =
    Adafruit_BNO055(55, 0x28, &Wire);

//--------------------------------------------------
// microROS
//--------------------------------------------------

rcl_allocator_t allocator;
rclc_support_t support;
rcl_node_t node;
rcl_publisher_t imu_pub;

sensor_msgs__msg__Imu imu_msg;

//--------------------------------------------------

void setup()
{
    set_microros_transports();

    Serial.begin(115200);
    delay(3000);

    //------------------------------------------------
    // I2C
    //------------------------------------------------

    Wire.begin(SDA_PIN, SCL_PIN);

    //------------------------------------------------
    // BNO055
    //------------------------------------------------

    if (!bno.begin())
    {
        Serial.println("BNO055 NOT FOUND");

        while (1)
        {
            delay(100);
        }
    }

    bno.setExtCrystalUse(true);

    Serial.println("BNO055 OK");

    //------------------------------------------------
    // microROS
    //------------------------------------------------

    allocator = rcl_get_default_allocator();

    rclc_support_init(
        &support,
        0,
        NULL,
        &allocator);

    rclc_node_init_default(
        &node,
        "bno055_node",
        "",
        &support);

    rclc_publisher_init_default(
        &imu_pub,
        &node,
        ROSIDL_GET_MSG_TYPE_SUPPORT(
            sensor_msgs,
            msg,
            Imu),
        "/imu/data");

    //------------------------------------------------
    // Message init
    //------------------------------------------------

    sensor_msgs__msg__Imu__init(&imu_msg);

    imu_msg.header.frame_id.data =
        (char *)"imu_link";

    imu_msg.header.frame_id.size = 8;
    imu_msg.header.frame_id.capacity = 9;

    //------------------------------------------------
    // Covariance
    //------------------------------------------------

    imu_msg.orientation_covariance[0] = 0.01;
    imu_msg.orientation_covariance[4] = 0.01;
    imu_msg.orientation_covariance[8] = 0.01;

    imu_msg.angular_velocity_covariance[0] = 0.01;
    imu_msg.angular_velocity_covariance[4] = 0.01;
    imu_msg.angular_velocity_covariance[8] = 0.01;

    imu_msg.linear_acceleration_covariance[0] = 0.02;
    imu_msg.linear_acceleration_covariance[4] = 0.02;
    imu_msg.linear_acceleration_covariance[8] = 0.02;

    //------------------------------------------------
    // Sync ROS Time
    //------------------------------------------------

    Serial.println("Sync ROS clock...");

    rmw_uros_sync_session(1000);

    if (rmw_uros_epoch_synchronized())
    {
        Serial.println("ROS Time Sync OK");
    }
    else
    {
        Serial.println("ROS Time Sync FAILED");
    }

    Serial.println("microROS Ready");
}

//--------------------------------------------------

void loop()
{
    //------------------------------------------------
    // ROS Timestamp
    //------------------------------------------------

    int64_t time_ns =
        rmw_uros_epoch_nanos();

    imu_msg.header.stamp.sec =
        (int32_t)(time_ns / 1000000000ULL);

    imu_msg.header.stamp.nanosec =
        (uint32_t)(time_ns % 1000000000ULL);

    //------------------------------------------------
    // Quaternion
    //------------------------------------------------

    imu::Quaternion quat =
        bno.getQuat();

    imu_msg.orientation.w = quat.w();
    imu_msg.orientation.x = quat.x();
    imu_msg.orientation.y = quat.y();
    imu_msg.orientation.z = quat.z();

    //------------------------------------------------
    // Gyroscope
    //------------------------------------------------

    imu::Vector<3> gyro =
        bno.getVector(
            Adafruit_BNO055::VECTOR_GYROSCOPE);

    imu_msg.angular_velocity.x =
        gyro.x();

    imu_msg.angular_velocity.y =
        gyro.y();

    imu_msg.angular_velocity.z =
        gyro.z();

    //------------------------------------------------
    // Linear Acceleration
    //------------------------------------------------

    imu::Vector<3> accel =
        bno.getVector(
            Adafruit_BNO055::VECTOR_LINEARACCEL);

    imu_msg.linear_acceleration.x =
        accel.x();

    imu_msg.linear_acceleration.y =
        accel.y();

    imu_msg.linear_acceleration.z =
        accel.z();

    //------------------------------------------------
    // Publish
    //------------------------------------------------

    rcl_publish(
        &imu_pub,
        &imu_msg,
        NULL);

    //------------------------------------------------
    // Calibration status
    //------------------------------------------------

    static uint32_t last_print = 0;

    if (millis() - last_print > 1000)
    {
        last_print = millis();

        uint8_t sys;
        uint8_t gyro_cal;
        uint8_t accel_cal;
        uint8_t mag_cal;

        bno.getCalibration(
            &sys,
            &gyro_cal,
            &accel_cal,
            &mag_cal);

        Serial.printf(
            "CAL Sys=%d Gyro=%d Acc=%d Mag=%d\n",
            sys,
            gyro_cal,
            accel_cal,
            mag_cal);
    }

    delay(20);
}