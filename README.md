# 🚗 CAR DASHBOARD USING CAN PROTOCOL

## 1. Project Overview

The **Car Dashboard Using CAN Protocol** is an embedded systems project developed using the LPC2129 ARM7 microcontroller. The project demonstrates communication between multiple microcontroller nodes using the Controller Area Network (CAN) protocol.

The system is designed to simulate important vehicle dashboard functions, including left and right indicators, wiper control, and vehicle status monitoring.

Three LPC2129 microcontroller boards are used to distribute the control and monitoring tasks. CAN communication enables these nodes to exchange vehicle status information reliably.

## 2. Objectives

- To understand and implement CAN protocol communication.
- To establish communication between three LPC2129 microcontroller boards.
- To control vehicle indicators using CAN messages.
- To control a wiper mechanism using an SG90 servo motor.
- To monitor vehicle functions through an LCD display.
- To understand transmitter and receiver operations in embedded systems.
- To integrate multiple hardware peripherals into one automotive application.

## 3. Hardware Requirements

| Component | Purpose |
|---|---|
| LPC2129 ARM7 Microcontroller | Main controller |
| CAN Transceiver | CAN bus communication interface |
| 16×2 LCD | Vehicle status display |
| Push Buttons / Switches | User input |
| LEDs | Left and right indicators |
| SG90 Servo Motor | Wiper movement simulation |
| Buzzer | Audio indication |
| Power Supply | Circuit power |
| Connecting Wires | Hardware interfacing |

## 4. Software Requirements

- Keil µVision IDE
- Embedded C
- Flash Magic
- UART Terminal
- Git and GitHub

## 5. System Architecture

The project consists of three LPC2129 microcontroller nodes connected through a CAN communication network.

### Node 1 – Transmitter

**Responsibilities:**
- Reads the input switches.
- Identifies the selected vehicle function.
- Generates the corresponding status information.
- Transmits the information through the CAN protocol.

### Node 2 – Indicator Receiver

**Responsibilities:**
- Receives CAN messages from Node 1.
- Extracts left and right indicator status.
- Controls the LED sequence.
- Left indicator: LEDs glow from left to right.
- Right indicator: LEDs glow from right to left.
- Displays indicator status through UART.

### Node 3 – Wiper Receiver

**Responsibilities:**
- Receives wiper-related CAN messages.
- Extracts the wiper status.
- Controls the SG90 servo motor.
- Wiper ON: Servo moves to 180°.
- Wiper OFF: Servo moves to 0°.
- Displays the corresponding vehicle status.

## 6. Working Principle

The complete system operates using CAN communication between three LPC2129 microcontrollers.

1. The user operates a switch connected to the transmitter node.
2. The transmitter reads the switch status.
3. The corresponding data is packed into a CAN message.
4. The CAN message is transmitted through the CAN bus.
5. The receiver nodes identify the message using its CAN identifier.
6. The appropriate receiver extracts the received data.
7. The corresponding vehicle function is activated.

### Indicator Operation

**Left Indicator:**
- When the left indicator switch is pressed, the transmitter sends the corresponding CAN data.
- Node 2 receives the message.
- LEDs glow sequentially from LED 0 to LED 7.

**Right Indicator:**
- When the right indicator switch is pressed, the transmitter sends the corresponding CAN data.
- Node 2 receives the message.
- LEDs glow sequentially from LED 7 to LED 0.

### Wiper Operation

**Wiper ON:**
- The transmitter sends the wiper ON status.
- Node 3 receives the message.
- The SG90 servo moves to 180°.

**Wiper OFF:**
- The transmitter sends the wiper OFF status.
- Node 3 receives the message.
- The SG90 servo moves to 0°.

## 7. CAN Communication

CAN (Controller Area Network) is a serial communication protocol commonly used in automotive applications.

It allows multiple electronic control units (ECUs) to communicate over a shared communication bus.

### CAN Features

- Multi-node communication.
- Message-based communication.
- Message identifier-based priority.
- Error detection.
- Reliable data transmission.
- Reduced wiring complexity.

### CAN Message Format

The project uses CAN messages containing:

| Field | Description |
|---|---|
| ID | Identifies the CAN message |
| RTR | Identifies data or remote frame |
| DLC | Number of data bytes |
| Data | Contains vehicle status information |

**Example:**

Indicator message ID: `0x100`

The first data byte contains the indicator status.

- Bit 1 – Left indicator
- Bit 2 – Right indicator

The receiver extracts these bits to determine which indicator should be activated.

*Note: Add the actual wiper CAN message ID and data-byte format used in your transmitter program.*

## 8. Hardware Interfacing

The following peripherals are interfaced with the LPC2129:

- GPIO pins for switches and LEDs.
- CAN controller pins for CAN communication.
- UART0 for serial communication and debugging.
- GPIO pins for LCD interfacing.
- PWM output for SG90 servo motor control.
- GPIO output for buzzer control.

## 10. Expected Output

| Input | Expected Operation |
|---|---|
| Left indicator switch | LEDs glow from left to right |
| Right indicator switch | LEDs glow from right to left |
| Wiper ON switch | Servo moves to 180° |
| Wiper OFF switch | Servo moves to 0° |
| Buzzer activation | Buzzer produces an alert |

## 11. Applications

- Automotive dashboard systems.
- Vehicle indicator control.
- Electronic control unit (ECU) communication.
- Automotive embedded systems.
- CAN-based distributed control systems.
- Vehicle monitoring applications.

## 12. Future Enhancements

- Add vehicle speed monitoring.
- Add engine temperature monitoring.
- Implement fuel-level indication.
- Include ultrasonic-based obstacle detection.
- Add real-time vehicle diagnostics.
- Integrate additional ECUs through CAN communication.

## 13. Learning Outcomes

Through this project, we gain practical knowledge of:

- ARM7 LPC2129 microcontroller programming.
- Embedded C programming.
- CAN protocol implementation.
- CAN transmitter and receiver configuration.
- UART serial communication.
- GPIO and peripheral interfacing.
- PWM-based servo motor control.
- Multi-node embedded system development.
- Hardware debugging and integration.

## 14. Conclusion

The Car Dashboard Using CAN Protocol demonstrates the implementation of a distributed automotive control system using three LPC2129 microcontrollers.

By integrating CAN communication with indicators, a servo-based wiper mechanism, and vehicle status monitoring, this project provides practical exposure to automotive embedded systems.

It also helps develop a strong understanding of CAN-based communication, peripheral interfacing, and real-time embedded system design.

