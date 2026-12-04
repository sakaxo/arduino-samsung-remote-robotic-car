# Remote and Hardware Configuration Guide

This guide explains how to configure the Arduino Samsung Remote-Controlled Robotic Car for different infrared (IR) remotes and motor arrangements.

The project was initially developed and tested using a Samsung TV remote. However, other compatible infrared remotes can also be used by identifying their command values and updating the corresponding definitions in the Arduino sketch.

Motor wiring and physical orientation may also vary depending on the robotic car chassis and how the motors are connected to the L298N motor driver.

This guide covers both configurations to help you adapt the project to your hardware.

---

## 1. Understanding Infrared Command Codes

When you press a button on an infrared remote, it transmits an encoded signal.

The IR receiver captures this signal, and the Arduino uses the IRremote library to decode it.

In this project, the Arduino reads the decoded command using:

```cpp
IrReceiver.decodedIRData.command
```

The received command is stored as an 8-bit value and compared with the configured command definitions in the sketch.

For example:

```cpp
#define FORWARD  0x56
#define BACKWARD 0x14
#define LEFT     0x59
#define RIGHT    0x51
#define STOP     0x55

#define SPEED_UP   0x40
#define SPEED_DOWN 0x5D
```

These are the command values used for the Samsung remote configuration during development.

**Important:** These values are not universal. Different remote models may transmit different command values.

## 2. What You Need

Before configuring the project, ensure you have:

- Arduino Nano.
- The robotic car hardware.
- Compatible IR receiver.
- The infrared remote you want to use.
- L298N motor driver.
- Four DC motors and a suitable chassis.
- USB cable for connecting the Arduino to your computer.
- Arduino IDE with the IRremote library installed.

## 3. Identify Your Remote's Command Codes

The project sketch already prints received IR command values to the Serial Monitor.

You can use this feature to identify the commands transmitted by your remote.

### Step 1: Connect the Arduino

Connect the Arduino Nano to your computer using a USB cable.

### Step 2: Upload the Project Sketch

Open `samsung_Remote_car.ino` in Arduino IDE and upload it to the Arduino Nano.

### Step 3: Open the Serial Monitor

In Arduino IDE:

1. Navigate to Tools → Serial Monitor.
2. Set the baud rate to `9600`.

You should see the startup message:

```text
IR REMOTE CONTROL CAR READY
Starting Speed: 150
```

### Step 4: Test Your Remote

Point your remote towards the IR receiver.

Press the buttons you want to use, one at a time.

The Serial Monitor should display messages similar to:

```text
Command: 0x46
Command: 0x15
Command: 0x44
Command: 0x43
```

The values above are examples only. Your remote will likely produce different command values.

### Step 5: Record the Command Values

Create a simple record of the buttons and their corresponding hexadecimal values.

For example:

| Remote Button | Received Command |
| ------------- | ---------------- |
| Up Arrow      | `0x46`           |
| Down Arrow    | `0x15`           |
| Left Arrow    | `0x44`           |
| Right Arrow   | `0x43`           |
| OK            | `0x40`           |
| Volume Up     | `0x09`           |
| Volume Down   | `0x07`           |

Replace these illustrative values with the actual values displayed by your remote.

## 4. Update the Command Definitions

Once you have identified the command values, open `samsung_Remote_car.ino`.

Locate the command definitions near the beginning of the sketch:

```cpp
#define FORWARD  0x56
#define BACKWARD 0x14
#define LEFT     0x59
#define RIGHT    0x51
#define STOP     0x55

#define SPEED_UP   0x40
#define SPEED_DOWN 0x5D
```

Replace the values with the corresponding codes from your remote.

For example:

```cpp
#define FORWARD  0x46
#define BACKWARD 0x15
#define LEFT     0x44
#define RIGHT    0x43
#define STOP     0x40

#define SPEED_UP   0x09
#define SPEED_DOWN 0x07
```

**The values in this example are illustrative. Always use the actual command values received from your remote.**

You do not need to change the movement functions simply because you are using a different remote. The command definitions determine which received buttons trigger the existing actions.

## 5. Assigning Your Preferred Buttons

You are not restricted to using the same buttons as the original Samsung remote configuration.

You can choose the buttons that make the most sense for your remote.

The project requires seven command mappings:

| Action         | Suggested Button |
| -------------- | ---------------- |
| Forward        | Up Arrow         |
| Backward       | Down Arrow       |
| Turn Left      | Left Arrow       |
| Turn Right     | Right Arrow      |
| Stop           | OK / Select      |
| Increase Speed | Volume Up        |
| Decrease Speed | Volume Down      |

You can change these assignments to suit your preferred remote.

Ensure that each selected button has a distinct command value within the configuration.

## 6. Motor Wiring and Direction Configuration

Correct motor grouping and direction are important for ensuring that the robotic car responds properly to movement commands.

### 6.1 Motor Grouping

The four DC motors should be organised into two groups according to the left and right sides of the vehicle:

- **Left Motor Group:** Connect both the front-left and rear-left motors to one output channel of the L298N motor driver.
- **Right Motor Group:** Connect both the front-right and rear-right motors to the other output channel of the L298N motor driver.

This allows the Arduino to control the left and right sides of the vehicle independently.

### 6.2 Verify Motor Rotation Direction

Before proceeding with the complete movement configuration, verify that both motors on each side rotate in the same physical direction.

For example:

- Both left-side motors must rotate in the same direction when powered.
- Both right-side motors must also rotate in the same direction when powered.

**Do not proceed if one motor on the same side rotates in the opposite direction from the other.**

If this happens, disconnect the power supply and reverse the two wires of the motor rotating in the opposite direction.

This ensures that both motors on each side work together rather than opposing each other.

### 6.3 Configure the Vehicle's Movement Direction

Once both motors on each side rotate consistently, proceed to test the vehicle's movement functions.

The movement functions in this project are configured for the motor arrangement used during development.

The physical orientation of the motors and their connections to the L298N can affect the direction in which each motor rotates.

If the entire vehicle moves in the opposite direction from what is expected, check the motor connections and orientation. You may need to interchange the wires of an affected motor or adjust the corresponding direction-control logic in the Arduino sketch.

Test the following:

| Command  | Expected Behaviour                    |
| -------- | ------------------------------------- |
| Forward  | Both sides drive the vehicle forward  |
| Backward | Both sides drive the vehicle backward |
| Left     | Vehicle turns left                    |
| Right    | Vehicle turns right                   |

### 6.4 Wiring Diagram

A detailed motor wiring diagram will be added in a future documentation update.

**Coming soon.**

## 7. Upload and Test

After configuring your remote and checking the motor connections:

1. Save the Arduino sketch.
2. Connect the Arduino Nano.
3. Upload the updated sketch.
4. Power the robotic car.
5. Test each directional button.
6. Test the stop button.
7. Test the speed adjustment buttons.
8. Confirm that each movement corresponds to the intended direction.

If a remote button does not work as expected, return to the Serial Monitor and verify its command value.

If a movement is incorrect, check the motor wiring and direction-control configuration.

## 8. Important Compatibility Notes

### Different Remotes Use Different Commands

A Samsung remote, LG remote, Sony remote or another infrared remote may transmit different command values.

Do not assume that the command values from one remote will work with another.

### The Project Reads the Command Field

The current implementation compares the decoded 8-bit command field rather than the complete infrared message.

Some remotes may use the same command value for different buttons or devices. The project does not currently distinguish commands using the full address and protocol information.

If you encounter duplicate command values or unexpected button behaviour, the decoding and command-matching logic may need to be extended.

### Infrared Protocol Compatibility

Not every infrared remote is guaranteed to work with this implementation.

The remote must use a protocol supported by the installed IRremote library, and the receiver must be able to capture and decode its signals.

### Button Repeat Behaviour

The current sketch ignores repeat events when processing commands.

This prevents repeated execution of the same command-processing operation while a button is held down.

The signal timeout is refreshed whenever an IR signal is decoded, including repeat signals.

## 9. Troubleshooting

| Problem                                                  | Possible Solution                                                  |
| -------------------------------------------------------- | ------------------------------------------------------------------ |
| No commands appear in Serial Monitor                     | Check the IR receiver wiring and remote batteries                  |
| Commands appear but the car does not move                | Verify the command definitions and motor connections               |
| A button triggers the wrong action                       | Check the assigned hexadecimal command value                       |
| Some remote buttons do not work                          | Verify protocol compatibility and decoded command values           |
| Speed buttons do not respond                             | Confirm the speed-up and speed-down mappings                       |
| One motor rotates opposite to the other on the same side | Reverse the wires of the affected motor                            |
| Car moves backward when forward is pressed               | Check motor wiring, orientation and direction-control logic        |
| Car turns in the wrong direction                         | Check the motor channel connections and turning logic              |
| The car stops unexpectedly                               | Check the receiver signal, remote behaviour and configured timeout |

## 10. Summary

Adapting the project to different hardware does not necessarily require rewriting the entire implementation.

For another infrared remote:

1. Identify the command values transmitted by your remote.
2. Map the selected buttons to the required actions.
3. Update the command definitions in the Arduino sketch.

For a different motor arrangement:

1. Group both left-side motors together and both right-side motors together.
2. Verify that both motors on each side rotate in the same physical direction.
3. Check the L298N motor channel connections.
4. Test the movement functions.
5. Adjust the wiring or direction-control logic where necessary.

These configurations make the project easier to adapt to different compatible infrared remotes and robotic car chassis.

---

## Project Links

- **GitHub Repository:** [Arduino Samsung Remote-Controlled Robotic Car](https://github.com/sakaxo/arduino-samsung-remote-robotic-car)
- **Project Demonstration:** [Watch on YouTube](https://www.youtube.com/watch?v=hDIvgPcCkmE)
- **Developer:** [Sebastian Akaxoxo](https://sebastian.xonovate.com/)
- **LinkedIn:** [Sebastian Akaxoxo](https://www.linkedin.com/in/sebastianakaxoxo/)
- **Facebook:** [Sebastian Akaxoxo](https://web.facebook.com/sebastian.akaxoxo/)
- **Xonovate Code Champions:** [Official Website](https://www.xonovatecodechampions.com/)

_Hands-On. Minds-On. Future-Ready._
