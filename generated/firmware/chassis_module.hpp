// Auto-generated header for chassis_module module
// Do not edit manually

#pragma once

#include <cstdint>
#include <string>
#include <cstddef>
#include <tuple>
#include "mc_firmware/super_types.hpp"

#include "chassis_module_types.hpp"

namespace mcan {

namespace chassis_module {

// Hardware information
struct Hardware_t {
    static constexpr const char* k_name = "chassis_module";
    static constexpr std::uint32_t k_time_stamp = 1774134000;
    static constexpr std::uint32_t k_hw_revision = 1;
    static constexpr std::uint32_t k_fw_revision = 1;
    static constexpr std::uint64_t k_unique_id = 0x10;
    static constexpr const char* k_description = "Chassis module for basic chassis control and monitoring";
};

// Message definitions

namespace commands {

/**
 * @brief Target Position
 * @details Command to set the target position of the chassis
 * @units degrees
 * @permission rw
 */
struct SetPosition {
    using Type = float;
    static constexpr const char* k_name = "set_position";
    static constexpr const char* k_group = "commands";
    static constexpr std::uint32_t k_base_address = 0x010;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value;
};

/**
 * @brief Control Mode
 * @details Command to set the control mode of the chassis
 * @default chassis_state::IDLE
 * @permission rw
 */
struct SetControlMode {
    using Type = ChassisState_t;
    static constexpr const char* k_name = "set_control_mode";
    static constexpr const char* k_group = "commands";
    static constexpr std::uint32_t k_base_address = 0x011;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    ChassisState_t value = {chassis_state::IDLE};
};

/**
 * @brief LED Mode
 * @details Command to set the LED mode of the chassis
 * @default led_mode::OFF
 * @permission rw
 */
struct SetLedMode {
    using Type = LedMode_t;
    static constexpr const char* k_name = "set_led_mode";
    static constexpr const char* k_group = "commands";
    static constexpr std::uint32_t k_base_address = 0x012;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    LedMode_t value = {led_mode::OFF};
};

}  // namespace commands

namespace states {

/**
 * @details Current position of the chassis
 * @units degrees
 * @permission r
 */
struct CurrentPosition {
    using Type = float;
    static constexpr const char* k_name = "current_position";
    static constexpr const char* k_group = "states";
    static constexpr std::uint32_t k_base_address = 0x013;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = false;

    float value;
};

/**
 * @details Current status of the chassis
 * @default chassis_status::OK
 * @permission r
 */
struct CurrentStatus {
    using Type = ChassisStatus_t;
    static constexpr const char* k_name = "current_status";
    static constexpr const char* k_group = "states";
    static constexpr std::uint32_t k_base_address = 0x014;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = false;

    ChassisStatus_t value = {chassis_status::OK};
};

/**
 * @details Current LED mode of the chassis
 * @default led_mode::OFF
 * @permission r
 */
struct CurrentLed {
    using Type = LedMode_t;
    static constexpr const char* k_name = "current_led";
    static constexpr const char* k_group = "states";
    static constexpr std::uint32_t k_base_address = 0x015;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = false;

    LedMode_t value = {led_mode::OFF};
};

}  // namespace states

namespace configs {

/**
 * @brief Discover Devices
 * @details This will trigger all devices on the bus to respond with their uniq ID that defines the hardware
 * @permission r
 */
struct DiscoverDevices {
    using Type = uint64_t;
    static constexpr const char* k_name = "discover_devices";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x001;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = false;

    uint64_t value;
};

/**
 * @brief Set Device Node ID
 * @details Set the device node ID of the module
 * @permission w
 */
struct SetDeviceNodeId {
    using Type = uint8_t;
    static constexpr const char* k_name = "set_device_node_id";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x002;
    static constexpr bool k_allow_read = false;
    static constexpr bool k_allow_write = true;

    uint8_t value;
};

/**
 * @brief Enter Configuration Mode
 * @details Command to enter configuration mode on all connected modules
 * @default 0
 * @permission w
 */
struct EnterConfigurationMode {
    using Type = uint8_t;
    static constexpr const char* k_name = "enter_configuration_mode";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x003;
    static constexpr bool k_allow_read = false;
    static constexpr bool k_allow_write = true;

    uint8_t value = {0};
};

/**
 * @details Device Identifier message
 * @permission r
 */
struct GetHardwareType {
    using Type = HardwareType_t;
    static constexpr const char* k_name = "get_hardware_type";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x004;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = false;

    HardwareType_t value;
};

/**
 * @brief Ping Module
 * @details Ping the module to check if it's alive, the counter will increment on each ping
 * @default 0
 * @permission w
 */
struct PingModule {
    using Type = uint8_t;
    static constexpr const char* k_name = "ping_module";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x005;
    static constexpr bool k_allow_read = false;
    static constexpr bool k_allow_write = true;

    uint8_t value = {0};
};

/**
 * @brief Flash Indicator LED
 * @details Command to flash the indicator LED on the module, useful for locating specific hardware
 * @default 0
 * @permission w
 */
struct FlashIndicatorLed {
    using Type = bool;
    static constexpr const char* k_name = "flash_indicator_led";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x006;
    static constexpr bool k_allow_read = false;
    static constexpr bool k_allow_write = true;

    bool value = {0};
};

/**
 * @details Proportional gain for the position PID controller
 * @default 1.0
 * @permission rw
 */
struct PidPositionKp {
    using Type = float;
    static constexpr const char* k_name = "PID_position_Kp";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x016;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {1.0};
};

/**
 * @details Integral gain for the position PID controller
 * @default 0.0
 * @permission rw
 */
struct PidPositionKi {
    using Type = float;
    static constexpr const char* k_name = "PID_position_Ki";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x017;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {0.0};
};

/**
 * @details Derivative gain for the position PID controller
 * @default 0.1
 * @permission rw
 */
struct PidPositionKd {
    using Type = float;
    static constexpr const char* k_name = "PID_position_Kd";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x018;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {0.1};
};

/**
 * @details Feedforward term for the position PID controller
 * @default 0.0
 * @permission rw
 */
struct PidPositionFeedforward {
    using Type = float;
    static constexpr const char* k_name = "PID_position_Feedforward";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x019;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {0.0};
};

/**
 * @details Maximum integral term for the position PID controller to prevent windup
 * @permission rw
 */
struct PidPositionMaxKi {
    using Type = float;
    static constexpr const char* k_name = "PID_position_max_Ki";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x01A;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value;
};

/**
 * @details Maximum output for the position PID controller
 * @permission rw
 */
struct PidPositionMaxOutput {
    using Type = float;
    static constexpr const char* k_name = "PID_position_max_output";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x01B;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value;
};

/**
 * @details Proportional gain for the velocity PID controller
 * @default 1.0
 * @permission rw
 */
struct PidVelocityKp {
    using Type = float;
    static constexpr const char* k_name = "PID_velocity_Kp";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x01C;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {1.0};
};

/**
 * @details Integral gain for the velocity PID controller
 * @default 0.0
 * @permission rw
 */
struct PidVelocityKi {
    using Type = float;
    static constexpr const char* k_name = "PID_velocity_Ki";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x01D;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {0.0};
};

/**
 * @details Derivative gain for the velocity PID controller
 * @default 0.1
 * @permission rw
 */
struct PidVelocityKd {
    using Type = float;
    static constexpr const char* k_name = "PID_velocity_Kd";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x01E;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {0.1};
};

/**
 * @details Feedforward term for the velocity PID controller
 * @default 0.0
 * @permission rw
 */
struct PidVelocityFeedforward {
    using Type = float;
    static constexpr const char* k_name = "PID_velocity_Feedforward";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x01F;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value = {0.0};
};

/**
 * @details Maximum integral term for the velocity PID controller to prevent windup
 * @permission rw
 */
struct PidVelocityMaxKi {
    using Type = float;
    static constexpr const char* k_name = "PID_velocity_max_Ki";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x020;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value;
};

/**
 * @details Maximum output for the velocity PID controller
 * @permission rw
 */
struct PidVelocityMaxOutput {
    using Type = float;
    static constexpr const char* k_name = "PID_velocity_max_output";
    static constexpr const char* k_group = "configs";
    static constexpr std::uint32_t k_base_address = 0x021;
    static constexpr bool k_allow_read = true;
    static constexpr bool k_allow_write = true;

    float value;
};

}  // namespace configs

// CAN MC Slave Interface
class McCanSlaveInterface_t {
public:
    commands::SetPosition set_position;
    commands::SetControlMode set_control_mode;
    commands::SetLedMode set_led_mode;
    states::CurrentPosition current_position;
    states::CurrentStatus current_status;
    states::CurrentLed current_led;
    configs::PidPositionKp PID_position_Kp;
    configs::PidPositionKi PID_position_Ki;
    configs::PidPositionKd PID_position_Kd;
    configs::PidPositionFeedforward PID_position_Feedforward;
    configs::PidPositionMaxKi PID_position_max_Ki;
    configs::PidPositionMaxOutput PID_position_max_output;
    configs::PidVelocityKp PID_velocity_Kp;
    configs::PidVelocityKi PID_velocity_Ki;
    configs::PidVelocityKd PID_velocity_Kd;
    configs::PidVelocityFeedforward PID_velocity_Feedforward;
    configs::PidVelocityMaxKi PID_velocity_max_Ki;
    configs::PidVelocityMaxOutput PID_velocity_max_output;

    // Write callbacks
    void callback_write_set_position(commands::SetPosition& variable);
    void callback_write_set_control_mode(commands::SetControlMode& variable);
    void callback_write_set_led_mode(commands::SetLedMode& variable);
    void callback_write_PID_position_Kp(configs::PidPositionKp& variable);
    void callback_write_PID_position_Ki(configs::PidPositionKi& variable);
    void callback_write_PID_position_Kd(configs::PidPositionKd& variable);
    void callback_write_PID_position_Feedforward(configs::PidPositionFeedforward& variable);
    void callback_write_PID_position_max_Ki(configs::PidPositionMaxKi& variable);
    void callback_write_PID_position_max_output(configs::PidPositionMaxOutput& variable);
    void callback_write_PID_velocity_Kp(configs::PidVelocityKp& variable);
    void callback_write_PID_velocity_Ki(configs::PidVelocityKi& variable);
    void callback_write_PID_velocity_Kd(configs::PidVelocityKd& variable);
    void callback_write_PID_velocity_Feedforward(configs::PidVelocityFeedforward& variable);
    void callback_write_PID_velocity_max_Ki(configs::PidVelocityMaxKi& variable);
    void callback_write_PID_velocity_max_output(configs::PidVelocityMaxOutput& variable);

    auto get_write_callbacks() {
        return std::make_tuple(
            std::make_pair(&McCanSlaveInterface_t::callback_write_set_position, &McCanSlaveInterface_t::set_position),
            std::make_pair(&McCanSlaveInterface_t::callback_write_set_control_mode, &McCanSlaveInterface_t::set_control_mode),
            std::make_pair(&McCanSlaveInterface_t::callback_write_set_led_mode, &McCanSlaveInterface_t::set_led_mode),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_position_Kp, &McCanSlaveInterface_t::PID_position_Kp),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_position_Ki, &McCanSlaveInterface_t::PID_position_Ki),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_position_Kd, &McCanSlaveInterface_t::PID_position_Kd),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_position_Feedforward, &McCanSlaveInterface_t::PID_position_Feedforward),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_position_max_Ki, &McCanSlaveInterface_t::PID_position_max_Ki),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_position_max_output, &McCanSlaveInterface_t::PID_position_max_output),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_velocity_Kp, &McCanSlaveInterface_t::PID_velocity_Kp),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_velocity_Ki, &McCanSlaveInterface_t::PID_velocity_Ki),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_velocity_Kd, &McCanSlaveInterface_t::PID_velocity_Kd),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_velocity_Feedforward, &McCanSlaveInterface_t::PID_velocity_Feedforward),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_velocity_max_Ki, &McCanSlaveInterface_t::PID_velocity_max_Ki),
            std::make_pair(&McCanSlaveInterface_t::callback_write_PID_velocity_max_output, &McCanSlaveInterface_t::PID_velocity_max_output)
        );
    }

    auto get_read_variables() {
        return std::make_tuple(
            &McCanSlaveInterface_t::set_position,
            &McCanSlaveInterface_t::set_control_mode,
            &McCanSlaveInterface_t::set_led_mode,
            &McCanSlaveInterface_t::current_position,
            &McCanSlaveInterface_t::current_status,
            &McCanSlaveInterface_t::current_led,
            &McCanSlaveInterface_t::PID_position_Kp,
            &McCanSlaveInterface_t::PID_position_Ki,
            &McCanSlaveInterface_t::PID_position_Kd,
            &McCanSlaveInterface_t::PID_position_Feedforward,
            &McCanSlaveInterface_t::PID_position_max_Ki,
            &McCanSlaveInterface_t::PID_position_max_output,
            &McCanSlaveInterface_t::PID_velocity_Kp,
            &McCanSlaveInterface_t::PID_velocity_Ki,
            &McCanSlaveInterface_t::PID_velocity_Kd,
            &McCanSlaveInterface_t::PID_velocity_Feedforward,
            &McCanSlaveInterface_t::PID_velocity_max_Ki,
            &McCanSlaveInterface_t::PID_velocity_max_output
        );
    }

    auto get_state_variables() {
        return std::make_tuple(
            &McCanSlaveInterface_t::current_position,
            &McCanSlaveInterface_t::current_status,
            &McCanSlaveInterface_t::current_led
        );
    }

    auto get_command_variables() {
        return std::make_tuple(
            &McCanSlaveInterface_t::set_position,
            &McCanSlaveInterface_t::set_control_mode,
            &McCanSlaveInterface_t::set_led_mode
        );
    }

    auto get_config_variables() {
        return std::make_tuple(
            &McCanSlaveInterface_t::PID_position_Kp,
            &McCanSlaveInterface_t::PID_position_Ki,
            &McCanSlaveInterface_t::PID_position_Kd,
            &McCanSlaveInterface_t::PID_position_Feedforward,
            &McCanSlaveInterface_t::PID_position_max_Ki,
            &McCanSlaveInterface_t::PID_position_max_output,
            &McCanSlaveInterface_t::PID_velocity_Kp,
            &McCanSlaveInterface_t::PID_velocity_Ki,
            &McCanSlaveInterface_t::PID_velocity_Kd,
            &McCanSlaveInterface_t::PID_velocity_Feedforward,
            &McCanSlaveInterface_t::PID_velocity_max_Ki,
            &McCanSlaveInterface_t::PID_velocity_max_output
        );
    }
};
}  // namespace chassis_module

}  // namespace mcan