/****************************************************************************
 * Copyright (c) 2023 PX4 Development Team.
 * SPDX-License-Identifier: BSD-3-Clause
 ****************************************************************************/
#pragma once

#include <cmath>

#include <px4_ros2/components/mode.hpp>
#include <px4_ros2/control/setpoint_types/experimental/attitude.hpp>
#include <px4_ros2/control/setpoint_types/fixedwing/lateral_longitudinal.hpp>

#include <rclcpp/rclcpp.hpp>

static const std::string kName = "FW Attitude Example";

class FwAttModeTest : public px4_ros2::ModeBase
{
public:
  explicit FwAttModeTest(rclcpp::Node & node)
  : ModeBase(node, kName)
  {
    // _att_setpoint = std::make_shared<px4_ros2::AttitudeSetpointType>(*this);
    _fw_setpoint = std::make_shared<px4_ros2::FwLateralLongitudinalSetpointType>(*this);

  }

  void onActivate() override {}

  void onDeactivate() override {}

  void updateSetpoint(float dt_s) override
  {
    // Setting constant angles and thrust.
    // _att_setpoint->update(-25.f * M_PI / 180.f, 2.2f * M_PI / 180.f, 0.f, {0.27f, 0.f, 0.f});
    
    px4_ros2::FwLateralLongitudinalSetpoint setpoint_s;

    // setpoint_s.withAirspeedDirection(0.F);
    // setpoint_s.withLateralAcceleration(2.F); // feedforward
    // setpoint_s.withAltitude(500.F);
    setpoint_s.withEquivalentAirspeed(9.F);
    
    px4_ros2::FwControlConfiguration config_s;
    /// TODO: Invalid flag
    // config_s.speed_weight = 2;
    config_s.withThrottleLimits(0.0, 0.0);


    // config_s.withTargetClimbRate(3.F);
    // config_s.withMaxAcceleration(5.F);
    // config_s.withThrottleLimits(0.4F, 0.6F);
    
    _fw_setpoint->update(setpoint_s, config_s);
  }

private:
  // std::shared_ptr<px4_ros2::AttitudeSetpointType> _att_setpoint;
  std::shared_ptr<px4_ros2::FwLateralLongitudinalSetpointType> _fw_setpoint;

};
