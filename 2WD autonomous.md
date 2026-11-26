# 2WD Autonomous Obstacle-Avoiding Car

## Architecture

| Component | Role |
| --- | --- |
| **HC-SR04 ultrasonic sensor** | Measures the distance to an obstacle. |
| **ESP32** | Uses the distance measurement to decide whether the car should drive, reverse, or turn. |
| **L298N motor driver** | Receives the direction and speed commands. |
| **Left and right motors** | Move the car in response to the motor driver's commands. |

## How it works

1. The HC-SR04 measures the distance to an obstacle.
2. The ESP32 decides whether the car should drive, reverse, or turn.
3. The ESP32 sends direction and speed commands to the L298N.
4. The L298N controls the left and right motors to move the car.

## Simulation

[Mokxi simulation link](https://mokxi.com/p/qb73w0pm_Z4Y0Toe?utm_source=share&utm_medium=link&ref=Ujdsk4AwqPUB_gs8yy2Sl7P1mygxNOcDYhEBTeayqaj1zVyOBMqZqrs)

## Sample Setup

<img width="2190" height="1060" alt="image" src="https://github.com/user-attachments/assets/20b71918-8665-4e4a-b74b-e51a614b7c27" />
