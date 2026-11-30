// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include "subsystems/SwerveModule.h"

#include "wpi/math/geometry/Rotation2d.hpp"
#include "wpi/units/voltage.hpp"

SwerveModule::SwerveModule() {
  // The drive encoder reports meters; the steer encoder reports radians.
  driveEncoder_.SetDistancePerPulse(constants::kDriveEncoderMPerPulse);
  steerEncoder_.SetDistancePerPulse(constants::kSteerEncoderRadPerPulse);
}

void SwerveModule::SetDesired([[maybe_unused]] wpi::math::SwerveModuleVelocity desired) {
  // TODO(2) Read the current steer angle from the steer encoder (radians) and wrap it in a wpi::math::Rotation2d
  //         (it takes a wpi::units::radian_t).

  // TODO(3) Ask the desired state to Optimize itself for the current angle, then to CosineScale itself, and keep
  //         the objects that come back. (They are new objects; the original is unchanged.)

  // TODO(4) Compute the drive volts (feedforward for the scaled speed plus the speed feedback) and the steer volts
  //         (the steer controller at the current angle and the optimized angle). Send each with
  //         driveMotor_.SetVoltage(...) and steerMotor_.SetVoltage(...). Use .value() to turn a unit type into a
  //         plain double, and wpi::units::volt_t{...} to turn a double into volts.

  // Placeholder so the project compiles: commands 0 volts until you finish the last step.
  driveMotor_.SetVoltage(wpi::units::volt_t{0.0});
  steerMotor_.SetVoltage(wpi::units::volt_t{0.0});
}
