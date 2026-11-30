// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "Robot.h"

#include "wpi/math/geometry/Rotation2d.hpp"
#include "wpi/math/kinematics/SwerveModuleVelocity.hpp"
#include "wpi/units/angle.hpp"
#include "wpi/units/velocity.hpp"

void Robot::TeleopPeriodic() {
  if (joystick_.GetTrigger()) {
    module_.SetDesired(wpi::math::SwerveModuleVelocity{
        wpi::units::meters_per_second_t{constants::kSetpointSpeed},
        wpi::math::Rotation2d{wpi::units::radian_t{constants::kSetpointAngle}}});
  } else {
    module_.SetDesired(wpi::math::SwerveModuleVelocity{wpi::units::meters_per_second_t{0.0}, wpi::math::Rotation2d{}});
  }
}

#ifndef RUNNING_WPILIB_TESTS
int main() {
  return wpi::StartRobot<Robot>();
}
#endif
