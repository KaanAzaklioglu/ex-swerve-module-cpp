// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#include <cmath>
#include <memory>

#include <catch2/catch_test_macros.hpp>

#include "Constants.h"
#include "Robot.h"
#include "subsystems/SwerveModule.h"
#include "wpi/math/geometry/Rotation2d.hpp"
#include "wpi/simulation/PWMMotorControllerSim.hpp"
#include "wpi/units/velocity.hpp"

// Visible smoke tests. They are a quick check before you ask for a score: the robot builds, the outputs are real
// numbers, the hardware is released when the SwerveModule is destroyed, and the drive motor is being driven.

TEST_CASE("robot constructs and is destroyed", "[smoke]") {
  auto robot = std::make_unique<Robot>();
  REQUIRE(robot != nullptr);
  robot.reset();
  SUCCEED();
}

TEST_CASE("outputs are finite for a standstill", "[smoke]") {
  SwerveModule module;
  module.SetDesired(wpi::math::SwerveModuleVelocity{wpi::units::meters_per_second_t{0.0}, wpi::math::Rotation2d{}});
  const double drive = wpi::sim::PWMMotorControllerSim(constants::kDriveMotorPort).GetThrottle();
  const double steer = wpi::sim::PWMMotorControllerSim(constants::kSteerMotorPort).GetThrottle();
  INFO("The motor outputs must be finite numbers.");
  REQUIRE((std::isfinite(drive) && std::isfinite(steer)));
}

TEST_CASE("construct, destroy, construct again", "[smoke]") {
  // If the SwerveModule keeps a motor or an encoder outside the class (a raw handle that is never freed), the second
  // construction fails because the port is still in use.
  auto first = std::make_unique<SwerveModule>();
  first.reset();
  INFO("Building a second SwerveModule failed: keep both motors and both encoders as members so they are freed with it.");
  std::unique_ptr<SwerveModule> second;
  REQUIRE_NOTHROW(second = std::make_unique<SwerveModule>());
}

TEST_CASE("drive motor is driven toward the desired speed", "[smoke]") {
  SwerveModule module;
  module.SetDesired(wpi::math::SwerveModuleVelocity{wpi::units::meters_per_second_t{1.0}, wpi::math::Rotation2d{}});
  const double throttle = wpi::sim::PWMMotorControllerSim(constants::kDriveMotorPort).GetThrottle();
  INFO("TODO 4: the drive motor is not being driven yet. Add the feedforward and the speed feedback and send the "
       "sum with driveMotor_.SetVoltage(...).");
  REQUIRE(throttle > 0.0);
}
