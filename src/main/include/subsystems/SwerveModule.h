// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include "Constants.h"
#include "wpi/drivers/motor/PWMSparkMax.hpp"
#include "wpi/hardware/rotation/Encoder.hpp"
#include "wpi/math/kinematics/SwerveModuleVelocity.hpp"

// Swerve module subsystem. Your job: fill in the four TODO markers (one here, three in SwerveModule.cpp) so the
// module turns to the commanded direction by the shortest way and drives at the commanded speed. The drive encoder
// reports meters and meters per second; the steer encoder reports radians. Run ./gradlew test for a quick check and
// ./gradlew grade for a score.
//
// In WPILib 2027 SwerveModuleVelocity::Optimize and CosineScale do not change the object you call them on: each
// returns a new object, and you must use that one.
class SwerveModule {
 public:
  SwerveModule();

  // Run the control loop for one 20 ms step. The grader calls this every step with a new SwerveModuleVelocity: the
  // wheel speed (a wpi::units::meters_per_second_t) and the module angle (a wpi::math::Rotation2d).
  void SetDesired(wpi::math::SwerveModuleVelocity desired);

 private:
  // TODO(1) Build the controllers: a wpi::math::SimpleMotorFeedforward<wpi::units::meters> for the drive from
  //         kKs, kKv and kKa, a wpi::math::PIDController for the drive wheel speed (kDriveKp) and a
  //         wpi::math::PIDController for the steer angle (kSteerKp and kSteerKd). Keep all three as members here.
  //         Include their headers from wpi/math/controller/. In the constructor, tell the steer controller that its
  //         input wraps around: EnableContinuousInput(-std::numbers::pi, std::numbers::pi).

  // Hardware lives in members: the destructor of each one frees its port when the SwerveModule is destroyed
  // (nothing for you to write). Order matters only for readability.
  wpi::Encoder driveEncoder_{constants::kDriveEncoderAChannel, constants::kDriveEncoderBChannel};
  wpi::Encoder steerEncoder_{constants::kSteerEncoderAChannel, constants::kSteerEncoderBChannel};
  wpi::PWMSparkMax driveMotor_{constants::kDriveMotorPort};
  wpi::PWMSparkMax steerMotor_{constants::kSteerMotorPort};
};
