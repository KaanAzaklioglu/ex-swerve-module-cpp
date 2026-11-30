// Copyright (c) FIRST and other WPILib contributors.
// Open Source Software; you can modify and/or share it under the terms of
// the WPILib BSD license file in the root directory of this project.

#pragma once

#include <numbers>

// Ports and the numbers you tune. The physical module (motors, gearing, wheel) is simulated by the grader, not by
// this project; its data sheet is in README.md. Plain doubles: speeds in meters per second, angles in radians, with
// 0 pointing along the robot and a positive angle turning the module counter-clockwise seen from above.
namespace constants {

inline constexpr int kDriveMotorPort = 0;
inline constexpr int kSteerMotorPort = 1;
inline constexpr int kDriveEncoderAChannel = 0;
inline constexpr int kDriveEncoderBChannel = 1;
inline constexpr int kSteerEncoderAChannel = 2;
inline constexpr int kSteerEncoderBChannel = 3;
inline constexpr int kJoystickPort = 0;

// Wheel radius from the data sheet, in meters.
inline constexpr double kWheelRadius = 0.0508;

// Published drive feedforward numbers (they match the data sheet in README.md). The drive works in meters.
inline constexpr double kKs = 0.0;    // volts (V), the drive
inline constexpr double kKg = 0.0;    // volts (V); a wheel on the floor has no gravity term
inline constexpr double kKv = 2.637;  // volts per meter per second (V/(m/s))
inline constexpr double kKa = 0.108;  // volts per meter per second squared (V/(m/s^2))

// Published steer feedforward numbers (optional: a position loop with P and D is enough). Radians.
inline constexpr double kSteerKv = 0.477;  // volts per radian per second (V/(rad/s))
inline constexpr double kSteerKa = 0.040;  // volts per radian per second squared (V/(rad/s^2))

// Numbers you are expected to tune.
inline constexpr double kDriveKp = 1.0;  // volts per m/s of wheel speed error
inline constexpr double kSteerKp = 5.0;  // volts per radian of steer error: how hard feedback pushes
inline constexpr double kSteerKd = 0.2;  // volts per rad/s of error rate: damps the turn (too little and the module rings)

// Speed and angle the scaffolding Robot class asks for while the trigger is held.
inline constexpr double kSetpointSpeed = 2.0;   // m/s
inline constexpr double kSetpointAngle = 2.4;   // rad

// distance per pulse = (distance per revolution) / (pulses per revolution)
// The drive encoder sits on the wheel shaft: one revolution is 2 * Pi * radius meters of travel.
inline constexpr int kEncoderPulsesPerRevolution = 4096;
inline constexpr double kDriveEncoderMPerPulse = 2.0 * std::numbers::pi * kWheelRadius / kEncoderPulsesPerRevolution;
// The steer encoder sits on the steer axis: one revolution is 2 * Pi radians.
inline constexpr double kSteerEncoderRadPerPulse = 2.0 * std::numbers::pi / kEncoderPulsesPerRevolution;

}  // namespace constants
