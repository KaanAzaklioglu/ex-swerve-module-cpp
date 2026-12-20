# Swerve module (C++)

Swerve module CAD: Codeblvd Swerve Module (self-made), CC BY 4.0 (creativecommons.org/licenses/by/4.0/)

## Goal

Make one simulated swerve module turn to a commanded direction by the shortest way and drive at a commanded speed. You write the control code in `SwerveModule::SetDesired`; a hidden grader drives it through several situations and gives you a score out of 100. Every 20 ms the grader hands you a `wpi::math::SwerveModuleVelocity`: a wheel speed (a `wpi::units::meters_per_second_t`, call `.value()` for a plain double) in metres per second and a module angle as a `wpi::math::Rotation2d`. Speeds are in metres per second and angles in radians: 0 points along the robot and a positive angle turns the module counter-clockwise seen from above.

## The real game

The replay CAD is one coaxial swerve module on the corner of a chassis: two motors on top (one drives, one steers), a red steering gear, and a fork that carries a 4 in wheel. The orange ring on the carpet is a Note from FRC 2024 CRESCENDO, 14 in across, for scale. The small orange wedge on the fork shows which way the module points.

## What is in this project

| Path | What it is |
| ---- | ---------- |
| `src/main/include/subsystems/SwerveModule.h` | The class you finish. One of the four numbered `TODO` markers is here (the members). |
| `src/main/cpp/subsystems/SwerveModule.cpp` | The other three `TODO` markers (`SetDesired`). The motors and encoders are members, so the destructor frees them for you. |
| `src/main/include/Constants.h` | Ports, the published feedforward numbers, and the numbers you tune. |
| `src/main/include/Robot.h`, `src/main/cpp/Robot.cpp` | Scaffolding robot (trigger drives the module). The grader does not use it. |
| `src/test/cpp/SwerveModuleSmokeTest.cpp` | Four quick checks (Catch2) you can run any time. |
| `hints/` | Three hints, from a small nudge to a near-solution. |
| `CREDITS.md` | Where the CAD and the code come from. |

There is no physics model in this project. The simulated module lives in the grader, so your code only talks to
motors and sensors, like on a real robot.

## Data sheet

| Item | Value |
| ---- | ----- |
| Drive motor | one NEO |
| Steer motor | one NEO 550 |
| Drive gearing | 6.75 to 1 |
| Steer gearing | 46.4 to 1 |
| Wheel radius | 0.0508 m |
| Drive inertia | 0.008 kg m^2 |
| Steer inertia | 0.15 kg m^2 |
| Steer travel | continuous, no stops |
| Start | wheel stopped, module angle 0 rad |
| Drive feedforward (metres) | kS 0, kG 0, kV 2.637, kA 0.108 |
| Steer feedforward (radians, optional) | kS 0, kG 0, kV 0.477, kA 0.040 |
| Loop time | 20 ms |
| Drive motor | PWM channel 0 |
| Steer motor | PWM channel 1 |
| Drive encoder | DIO channels 0 and 1 (reports metres and metres per second) |
| Steer encoder | DIO channels 2 and 3 (reports radians) |

## What is scored

Each item below is worth part of the 100 points. The grader tells you what it measured, never the limits it compares against.

- Steers to the commanded direction (the module may point at the angle or exactly the opposite way with the wheel reversed).
- Drives at the commanded speed.
- Takes the shortest turn.
- Does not drive sideways or backwards while turning.
- Settles quickly on a new angle.
- Still steers right when the inertia, the gearing or the battery changes.
- Still drives at speed when the inertia, the gearing or the battery changes.
- Does not draw absurd current.

A score of 85 or more out of 100 is a green. If the module never gets near the commanded direction, the other checks are not scored, so start by making it turn to the goal.

## How to run it

1. `./gradlew test` builds your code and runs the four smoke tests (release build only). On the starter exactly one is red and its message names the step to do next. Make that one green first. The very first C++ build downloads about 140 MB of WPILib files, so give it a minute.
2. `./gradlew grade` downloads the grader (once), runs your `SwerveModule` through the scenarios and prints a score table
   with a short tip for every check that lost points. Run it as often as you like. Type the whole word `grade`: a shortened name such as `gr` is refused with a message.

The C++ grader is built for Linux: x86_64 (Codespaces and x86_64 dev containers) and, when the template lists it, arm64 (an arm64 Linux dev container, for example one built on an Apple-silicon Mac; the starter picks the right grader by itself). On any other kind of computer `./gradlew grade` stops with a message that says so.

The grade also writes two files under `build/codeblvd/`:

- `score.json`: the table in machine-readable form.
- `trace.json`: the recorded run of the practice scenario (wheel speed, steer angle, goals, voltages, currents over time). The Codeblvd viewer plays it back (see "See your run" below).

A line per grade is added to `.codeblvd/history.jsonl` in this project so you can see your own progress. It stays on your computer.

## See your run

1. `./gradlew grade` writes `build/codeblvd/trace.json`.
2. Get the file. On your own computer it is already in the project folder. In a Codespace, open `build/codeblvd`,
   right-click `trace.json` in the Explorer and choose Download. If you do not see Download, open the file, copy all
   its text and use the paste box in step 3.
3. Open the Codeblvd site, open the Swerve module page and choose "Watch a run on the real CAD". Then choose the file or
   drop it on the page, or open "Paste the file text" and paste it.
4. The score shown there comes from your file and is not verified. The real score is the one `./gradlew grade` prints
   and `score.json` holds.

## Hints

Try on your own for ten minutes first. Then open `hints/hint-1.md`. Still stuck? `hint-2.md`, then `hint-3.md`.

## A simplified model

This is a simplified simulation. The drive and the steer are two separate motors that never affect each other, and the wheel never touches a floor: there is no traction, no scrub, no weight on the wheel and no coupling between turning and driving. A real module also needs SysId to measure its feedforward numbers, and real wheels slip, wear and pull the robot sideways while the module turns.

## Optional note

Write one line for yourself: what changed on the module when you stopped using the object that `Optimize` returns?
