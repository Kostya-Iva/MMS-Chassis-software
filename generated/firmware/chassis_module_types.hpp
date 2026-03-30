// Auto-generated types for chassis_module module
//
// DO NOT EDIT MANUALLY
//

#pragma once

#include <cstdint>
#include <string>
#include <cstddef>
#include "mc_firmware/super_types.hpp"

#include "mcan_basic_module_types.hpp"

namespace mcan {

namespace chassis_module {

// Using declarations for included namespaces
using namespace mcan::mcan_basic_module;

// Forward declarations
enum class ChassisState_t : std::uint8_t;
enum class ChassisStatus_t : std::uint8_t;
enum class LedMode_t : std::uint8_t;

// Type definitions

/**
 * @brief Chassis State Value
 * Possible states of the chassis
 */
enum class ChassisState_t : std::uint8_t {
    IDLE = 0,
    CHANGE_POSITION = 1,
    ZERO_POSITION = 2,
    ERROR = 3,
};

/**
 * @brief Chassis Status
 * Possible statuses of the chassis
 */
enum class ChassisStatus_t : std::uint8_t {
    OK = 0,
    FAILED = 1,
};

/**
 * @brief LED Mode
 * Possible modes for the chassis LEDs
 */
enum class LedMode_t : std::uint8_t {
    OFF = 0,
    ON = 1,
    BLINK = 2,
};

}  // namespace chassis_module

}  // namespace mcan