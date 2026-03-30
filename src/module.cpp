#include "module.hpp"
#include "i2c.hpp"
#include "main.hpp"
#include "main_prog.hpp"
#include "status.hpp"
#include "stmepic.hpp"
#include "MT6701.hpp"
#include "DCmotorHbridge.hpp"

#include "gpio.hpp"
#include <cmath>

std::shared_ptr<ModuleType> module;

se::Status module_task(se::SimpleTask &, void *args) {
  (void)args;
  module->control_loop();
  return se::Status::OK();
}

extern TIM_HandleTypeDef htim1;
se::movement::PIDController chassis_pid_position;
se::controller::PidConfig current_position_pid_config;

std::shared_ptr<se::encoders::EncoderAbsoluteMagneticMT6701> encoder;
std::shared_ptr<se::motor::DCMotorHBridge> motor;
std::shared_ptr<se::GpioPin> motor_dir_pin;
se::SimpleTask chassis_control_task;

//Added function
se::Status chassis_control_function(se::SimpleTask &task, void *arg)
{
    if (encoder->device_ok())
    {
        float current_angle = encoder->get_angle();

        module->get_interface().current_position.value = current_angle;
        module->get_interface().current_status.value = se::chassis_module::chassis_status::OK;
       
        float target_position = module->get_interface().set_position.value;
        auto mode = module->get_interface().set_control_mode.value;

        switch (mode)
        {
            case chassis_module::chassis_state::IDLE:
            { 
              motor->set_velocity(0.0f);   
              break;
            }
            case chassis_module::chassis_state::ZERO_POSITION:
            {
              encoder->set_offset(encoder->read_angle());
              motor->set_velocity(0.0f);
              break;
            }
            case chassis_module::chassis_state::CHANGE_POSITION:
            {
              current_position_pid_config.kp = module->get_interface().PID_position_Kp.value;
              current_position_pid_config.ki = module->get_interface().PID_position_Ki.value;
              current_position_pid_config.kd = module->get_interface().PID_position_Kd.value;
              
              chassis_pid_position.set_position_pid_config(current_position_pid_config);

              se::movement::MovementState current_state;
              current_state.position = current_angle;
              current_state.velocity = encoder->get_velocity();
              
              se::movement::MovementState target_state;
                target_state.mode = se::movement::MovementControlMode::POSITION;
                target_state.position = target_position;

              se::movement::MovementState out_state = chassis_pid_position.calculate(current_state, target_state);
              motor->set_velocity(out_state.velocity);
              break;
            }
            case chassis_module::chassis_state::ERROR:
            {
              motor->set_velocity(0.0f);
              break;
            }
            default:
            {
              motor->set_velocity(0.0f);
              break;
            }
        }
        
        return se::Status::OK();
    }
    else
    {
        motor->set_velocity(0.0f);
        return se::Status::IOError("Encoder Error!");
    }
}


se::Status init_board() {
  STMEPIC_ASSING_TO_OR_RETURN(
      i2c,
      se::I2C::Make(hi2c2, pin_i2c_sda, pin_i2c_scl, se::HardwareType::DMA));

  STMEPIC_ASSING_TO_OR_RETURN(uart,
                              se::UART::Make(huart4, se::HardwareType::DMA));

  auto maybe_module = ModuleType::Make(nullptr, get_unique_id());
  if (!maybe_module.ok()) {
    return se::Status::Invalid(maybe_module.status().to_string().c_str());
  }
  module = maybe_module.valueOrDie();

  task_module_control_loop.task_init(module_task, nullptr, 1, nullptr, 1048,
                                     tskIDLE_PRIORITY + 1, "ModuleControlLoop");
  task_module_control_loop.task_run();

  module->start_driver();
  
  // To access interface variables.
  // module->get_interface()

  ////////////////////////////////////////////////////////////////////////////
  /// PLACE FOR YOUR CUSTOM MODULES INITIALIZATION
  
  auto encoder_res = stmepic::encoders::EncoderAbsoluteMagneticMT6701::Make(i2c);
  if (encoder_res.ok()) {
      encoder = encoder_res.valueOrDie();
  }

  motor_dir_pin = std::make_shared<se::GpioPin>(GPIOA, GPIO_PIN_5); // pin definition
  motor = std::make_shared<stmepic::motor::DCMotorHBridge>(htim1, TIM_CHANNEL_1, *motor_dir_pin);
  motor->set_max_velocity(1.0f); 
  motor->device_start();

  chassis_control_task.task_init(chassis_control_function, nullptr, 1000, nullptr, 1024,
                                 tskIDLE_PRIORITY + 2, "ChassisControl");
  chassis_control_task.task_run();

  return se::Status::OK();
}