#pragma once
#include "encoder_magnetic.hpp"
#include "i2c.hpp"
#include "main.hpp"
#include "main_prog.hpp"
#include "status.hpp"
#include "stmepic.hpp"
#include "uart.hpp"

#include "MT6701.hpp"
#include "uart.hpp"

#include "can_mc_driver.hpp"
#include "mc_firmware/can_base.hpp"
#include "mc_firmware/mc_common.hpp"

//ADDED
#include "chassis_module.hpp"
#include "pid.hpp"

uint32_t get_unique_id() {
  uint32_t t1 = HAL_GetUIDw0();
  uint32_t t2 = HAL_GetUIDw1();
  uint32_t t3 = HAL_GetUIDw2();
  return (t1 ^ t2 ^ t3) & 0x1FFFFF; // Return only the lower 21 bits
}

se::SimpleTask task_module_control_loop;

///////////////////////////////////////////////////////////////////////////////
/// PLACE FOR YOUR CUSTOM MODULES INITIALIZATION AND DEFINITIONS
extern se::movement::MovementState_t target_state;
extern mcan::chassis_module::ChassisState_t current_mode;

extern se::movement::PIDController chassis_pid_position;
extern se::movement::PIDController chassis_pid_velocity;
extern se::controller::PidConfig current_position_pid_config;
extern se::controller::PidConfig current_velocity_pid_config;
// REPLACE THIS WITH YOUR MODULE include FILE and appropriate type definitions
//
// notice that the only thing that you will require to change in the module
// names in 3 places.
//
// the 'motor_hat' part to your module name

using ModuleType = mcan::McSlaveDriver<mcan::chassis_module::McCanSlaveInterface_t,
                                       mcan::chassis_module::Hardware_t>;
extern std::shared_ptr<ModuleType> module;

// Don;t forget to implement the write callbacks for your module in the
// module.cpp file
// example callback look like this for the set_motor_position variable in the
// motor_hat module

void mcan::chassis_module::McCanSlaveInterface_t::callback_write_set_position(
    commands::SetPosition &variable) 
    {target_state.position = variable.value;}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_set_control_mode(
    commands::SetControlMode &variable) 
    {current_mode = variable.value;}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_set_led_mode(
    commands::SetLedMode &variable) {}

void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_position_Kp(
  configs::PidPositionKp &variable) 
  {current_position_pid_config.p = variable.value; 
   chassis_pid_position.update_config(current_position_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_position_Ki(
  configs::PidPositionKi &variable)
  {current_position_pid_config.i = variable.value; 
   chassis_pid_position.update_config(current_position_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_position_Kd(
  configs::PidPositionKd &variable)
  {current_position_pid_config.d = variable.value; 
   chassis_pid_position.update_config(current_position_pid_config);}

void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_position_Feedforward(
  configs::PidPositionFeedforward &variable) 
  {current_position_pid_config.f = variable.value; 
  chassis_pid_position.update_config(current_position_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_position_max_Ki(
  configs::PidPositionMaxKi &variable) 
  {current_position_pid_config.maxIOutput = variable.value; 
   chassis_pid_position.update_config(current_position_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_position_max_output(
  configs::PidPositionMaxOutput &variable)
  {current_position_pid_config.maxOutput = variable.value;
   current_position_pid_config.minOutput = -variable.value;
   chassis_pid_position.update_config(current_position_pid_config);}

void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_velocity_Kp(
  configs::PidVelocityKp &variable) 
  {current_velocity_pid_config.p = variable.value; 
   chassis_pid_velocity.update_config(current_velocity_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_velocity_Ki(
  configs::PidVelocityKi &variable)
  {current_velocity_pid_config.i = variable.value; 
   chassis_pid_velocity.update_config(current_velocity_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_velocity_Kd(
  configs::PidVelocityKd &variable)
  {current_velocity_pid_config.d = variable.value; 
   chassis_pid_velocity.update_config(current_velocity_pid_config);}

void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_velocity_Feedforward(
  configs::PidVelocityFeedforward &variable)  
  {current_velocity_pid_config.f = variable.value; 
   chassis_pid_velocity.update_config(current_velocity_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_velocity_max_Ki(
  configs::PidVelocityMaxKi &variable) 
  {current_velocity_pid_config.maxIOutput = variable.value; 
   chassis_pid_velocity.update_config(current_velocity_pid_config);}
void mcan::chassis_module::McCanSlaveInterface_t::callback_write_PID_velocity_max_output(
  configs::PidVelocityMaxOutput &variable)
  {current_velocity_pid_config.maxOutput = variable.value; 
   chassis_pid_velocity.update_config(current_velocity_pid_config);}
// example for the pid gain p variable in the motor_hat module
// void mcan::motor_hat::McCanSlaveInterface_t::callback_write_pid_gain_p(
//     configs::PidGainP &variable) {}
