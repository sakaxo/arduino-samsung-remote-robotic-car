# Arduino Samsung Remote-Controlled Robotic Car

A four-wheel robotic car built with an Arduino Nano and controlled using an infrared (IR) remote.

The project uses a Samsung TV remote for directional movement and speed adjustment. An infrared receiver captures button commands and passes them to the Arduino Nano, which processes the commands and controls the DC motors through an L298N motor driver.

Developed by **Sebastian Akaxoxo** as part of **Xonovate Code Champions** robotics and hands-on engineering initiatives.

---

## Project Demonstration

Watch the robotic car in action:

[![Arduino Samsung Remote-Controlled Robotic Car](https://img.youtube.com/vi/hDIvgPcCkmE/0.jpg)](https://www.youtube.com/watch?v=hDIvgPcCkmE)

**YouTube Demo:** [Watch the project demonstration](https://www.youtube.com/watch?v=hDIvgPcCkmE)

---

## Project Overview

This project explores the application of infrared communication in robotics.

It demonstrates how a standard television remote can be repurposed as a controller for a robotic vehicle. By receiving and interpreting infrared signals, the Arduino Nano translates remote button presses into movement and speed-control instructions.

The current implementation uses:

- Directional arrow buttons to control movement.
- A configured remote button to stop the vehicle.
- Volume buttons to increase or decrease motor speed.

Although the project was developed and tested using a Samsung TV remote, it can be configured to work with other compatible infrared remotes by identifying and updating their command codes.

## Features

- Infrared remote-controlled movement.
- Arduino Nano-based control system.
- Four-wheel DC motor drive.
- L298N motor driver integration.
- Forward and backward movement.
- Left and right turning.
- Remote-controlled stopping.
- Adjustable motor speed using volume buttons.
- Configurable infrared command mappings.
- Automatic stopping when no IR signal is received within the configured timeout.

## Hardware Components

| Component          | Purpose                           |
| ------------------ | --------------------------------- |
| Arduino Nano       | Main microcontroller              |
| Samsung TV Remote  | Sends movement and speed commands |
| IR Receiver        | Receives infrared signals         |
| L298N Motor Driver | Controls the DC motors            |
| 4 DC Motors        | Drive the robotic car             |
| Four-wheel Chassis | Mechanical platform               |
| Power Supply       | Powers the system                 |

## Motor Wiring and Direction Configuration

Correct motor grouping and direction are important for ensuring that the robotic car responds properly to movement commands.

### Motor Grouping

The four DC motors should be organised into two groups according to the left and right sides of the vehicle:

- **Left Motor Group:** Connect the front-left and rear-left motors to one output channel of the L298N motor driver.
- **Right Motor Group:** Connect the front-right and rear-right motors to the other output channel of the L298N motor driver.

This arrangement allows the Arduino to control the left and right sides of the vehicle independently.

### Important: Verify Motor Rotation Direction

Before testing the complete robotic car, verify that the motors on each side rotate in the same physical direction.

For example:

- Both left-side motors must rotate in the same direction when powered.
- Both right-side motors must also rotate in the same direction when powered.

**Do not proceed with the full movement configuration if one motor on the same side rotates in the opposite direction from the other.**

If this happens, disconnect the power supply and reverse the two wires of the motor rotating in the opposite direction.

Once the motors on each side rotate consistently, proceed to test the forward, backward, left and right movement functions.

### Motor Direction and Orientation

The movement functions in this project are configured for the motor arrangement used during development.

The physical orientation of the motors and their connections to the L298N can affect the direction in which each motor rotates.

If the robotic car moves in the opposite direction from what is expected, check the motor connections and orientation. You may need to interchange the wires of an affected motor or adjust the corresponding direction-control logic in the Arduino sketch.

Before completing the setup, confirm that:

- Both left-side motors operate together.
- Both right-side motors operate together.
- Both sides move the vehicle forward when the forward command is issued.
- Both sides move the vehicle backward when the backward command is issued.
- The left and right turning commands produce the intended movement.

### Wiring Diagram

A detailed motor wiring diagram will be added in a future documentation update.

**Coming soon.**

## Software and Development Tools

| Tool / Technology      | Application                            |
| ---------------------- | -------------------------------------- |
| Arduino IDE            | Development environment                |
| C/C++                  | Programming language                   |
| Arduino Nano           | Microcontroller platform               |
| IRremote Library       | Infrared signal reception and decoding |
| Infrared Communication | Remote-control communication           |

## How It Works

The robotic car operates through the following sequence:

1. The user presses a button on the infrared remote.
2. The remote transmits an infrared signal.
3. The IR receiver captures the signal.
4. The Arduino Nano decodes and processes the received command.
5. The command is compared with the configured movement or speed-control mappings.
6. The Arduino sends the appropriate control signals to the L298N motor driver.
7. The motor driver controls the DC motors to produce the requested movement.

### Remote Control Functions

The current Samsung remote configuration uses the following button functions:

| Remote Button          | Function             |
| ---------------------- | -------------------- |
| Up Arrow               | Move forward         |
| Down Arrow             | Move backward        |
| Left Arrow             | Turn left            |
| Right Arrow            | Turn right           |
| Configured Stop Button | Stop the car         |
| Volume Up              | Increase motor speed |
| Volume Down            | Decrease motor speed |

The actual hexadecimal command values are defined in the Arduino sketch.

**Note:** Other infrared remotes may transmit different command values. Refer to [REMOTE_CONFIGURATION.md](doc/REMOTE_CONFIGURATION.md) for instructions on identifying and configuring your remote.

## System Architecture

```text
       Infrared Remote
              |
              | Infrared Signal
              v
          IR Receiver
              |
              v
          Arduino Nano
              |
              | Motor Control Signals
              v
        L298N Motor Driver
              |
       +------+------+
       |             |
       v             v
  Left Motor     Right Motor
    Group          Group
       |             |
       v             v
  Front + Rear   Front + Rear
     Motors        Motors
```

## Getting Started

### Hardware Requirements

- Arduino Nano.
- Compatible infrared remote.
- Compatible infrared receiver.
- L298N motor driver.
- Four DC motors.
- Four-wheel robotic chassis.
- Suitable power supply.
- USB cable for programming.

### Software Requirements

- Arduino IDE.
- Arduino Nano board support.
- IRremote library.

### Installation

**1. Clone the repository**

```bash
git clone https://github.com/sakaxo/arduino-samsung-remote-robotic-car.git
```

**2. Navigate to the project directory**

```bash
cd arduino-samsung-remote-robotic-car
```

**3. Open the Arduino sketch**

Open `samsung_Remote_car.ino` in Arduino IDE.

**4. Install the IRremote library**

In Arduino IDE:

1. Open Sketch → Include Library → Manage Libraries.
2. Search for `IRremote`.
3. Install the IRremote library.

**5. Configure the Arduino Nano**

- Connect the Arduino Nano to your computer.
- Navigate to Tools → Board.
- Select Arduino Nano.
- Select the appropriate processor.
- Select the correct COM port.

Depending on your board's bootloader, you may need to select either ATmega328P or ATmega328P (Old Bootloader).

**6. Upload the sketch**

Compile and upload `samsung_Remote_car.ino` to the Arduino Nano.

**7. Configure and test the hardware**

- Verify the left and right motor groupings.
- Confirm that both motors on each side rotate in the same physical direction.
- Verify the vehicle's forward and backward movement.
- Test the turning functions.
- Test the remote-control and speed-adjustment functions.

If you are using a different remote, configure its command values by following the [remote configuration guide](doc/REMOTE_CONFIGURATION.md).

## Motor Speed Control

The project uses PWM output through the L298N motor driver's enable pins to control motor speed.

The current implementation defines:

- Initial speed: `150`
- Minimum speed: `100`
- Maximum speed: `255`
- Speed adjustment step: `25`

The volume-up button increases the motor speed, while the volume-down button decreases it.

The speed is constrained within the configured minimum and maximum values.

Both motor channels receive the same PWM speed setting in the current implementation.

## Safety and Behaviour

The sketch includes a signal timeout mechanism.

When no infrared signal is received within the configured timeout period of 300 milliseconds, the robotic car is stopped.

The timeout provides an additional stopping condition if the remote signal is interrupted. It should not be treated as a substitute for an emergency stop or safe testing practices.

Before changing motor wiring, disconnect the power supply. Test the vehicle on a clear surface and keep hands away from moving wheels.

## Remote Configuration

The project was initially configured using a Samsung TV remote. However, different remote models and manufacturers may use different infrared command values.

You can use another compatible remote by identifying its button commands and updating the corresponding definitions in the Arduino sketch.

See the detailed guide:

**[Configuring Your Own Infrared Remote](doc/REMOTE_CONFIGURATION.md)**

## Project Objectives

This project aims to:

- Explore infrared communication in robotics.
- Understand how infrared signals are received and decoded.
- Develop practical Arduino programming skills.
- Understand motor driver and DC motor control.
- Apply embedded systems concepts to a functional robotic prototype.
- Encourage experimentation and problem-solving through hands-on engineering.

## Future Development

Potential areas for further development include:

- Exploring alternative wireless communication technologies.
- Integrating obstacle detection sensors.
- Exploring autonomous navigation.
- Introducing additional intelligent control capabilities.

These are potential development directions and are not represented as implemented features.

## Project Attribution

**Developer:** Sebastian Akaxoxo

**Initiative:** [Xonovate Code Champions](https://www.xonovatecodechampions.com/)

**Motto:** Hands-On. Minds-On. Future-Ready.

This project forms part of Xonovate Code Champions' efforts to equip young learners with practical skills in robotics, electronics, embedded systems and programming through hands-on experimentation and project-based learning.

## Connect

### Developer

**Sebastian Akaxoxo**

Multidisciplinary Technology Professional | Software Engineer | Robotics & Embedded Systems | Technology Entrepreneur

- **Personal Website:** [https://sebastian.xonovate.com/](https://sebastian.xonovate.com/)
- **LinkedIn:** [https://www.linkedin.com/in/sebastianakaxoxo/](https://www.linkedin.com/in/sebastianakaxoxo/)
- **Facebook:** [https://web.facebook.com/sebastian.akaxoxo/](https://web.facebook.com/sebastian.akaxoxo/)
- **GitHub:** [https://github.com/sakaxo](https://github.com/sakaxo)

### Xonovate Code Champions

- **Official Website:** [https://www.xonovatecodechampions.com/](https://www.xonovatecodechampions.com/)

_Hands-On. Minds-On. Future-Ready._

---

_Building practical skills through experimentation, creativity and innovation._
