# 🐍 Snake Game for ESP32

A recreation of the classic Snake game developed on an **- Seeed Studio XIAO ESP32S3** using an **8×8 LED matrix (MAX7219)**. The project was implemented in **C++** with the Arduino IDE and includes the complete game logic, user input handling, and display control through software-based SPI communication.

---

## 📖 Overview

This project was developed as a way to strengthen programming skills for embedded systems while working directly with hardware peripherals.

The game includes:

- Snake movement
- Food generation
- LED matrix display control

Unlike many implementations that rely on external libraries for the display driver, this project communicates with the MAX7219 using **software SPI (bit-banging)**.

---

## 🔧 Hardware

- Seeed Studio XIAO ESP32S3
- MAX7219 LED Matrix (8×8)
- Breadboard
- Jumper wires

---

## 💻 Software

- Arduino IDE
- C++
- Embedded Programming

---

## ⚙ Features

- Real-time game execution
- Random food generation
- Snake body growth
- Dynamic refresh of LED matrix
- Software SPI implementation

---

## 📂 Project Structure

```
snake-game-esp32/
│
├── Snake_Game.ino
├── MAX7219.cpp
├── MAX7219.h
├── README.md
```

*(Modify this section according to the files included in your repository.)*

---

## 🧠 Concepts Applied

This project applies several concepts commonly used in embedded systems:

- Embedded programming
- Digital electronics
- Microcontroller programming
- GPIO manipulation
- Software SPI (Bit-Banging)
- Real-time control
- Finite State Logic
- C++ programming

## Hardware Specifications

**Microcontroller**
- Seeed Studio XIAO ESP32S3

**Display**
- MAX7219 8×8 LED Matrix Module

**Programming Language**
- C++

**Development Environment**
- Arduino IDE

**Communication Protocol**
- Software SPI (Bit-Banging)

**Power Supply**
- USB Type-C (5 V)

##Hardware Connection Diagram

 Seeed Studio XIAO ESP32S3
                +--------------------------------+
                |                                |
                |      D1 (GPIO2)  -----------+----------------> DIN
                |                             |
                |      D2 (GPIO3)  -----------+----------------> CS (LOAD)
                |                             |
                |      D3 (GPIO4)  -----------+----------------> CLK
                |                             |
                |      5V         ------------+----------------> VCC
                |                             |
                |      GND        ------------+----------------> GND
                |                                |
                +--------------------------------+
                                      │
                                      │
                                      ▼
                     +----------------------------------+
                     |      MAX7219 LED Matrix Module   |
                     |                                  |
                     |   DIN   ◄──────── GPIO2 (D1)     |
                     |   CS    ◄──────── GPIO3 (D2)     |
                     |   CLK   ◄──────── GPIO4 (D3)     |
                     |   VCC   ◄──────── 5V             |
                     |   GND   ◄──────── GND            |
                     +----------------------------------+



## 📸 Demonstration

Images and demonstration videos will be added in future updates.

---

## 👨‍💻 Author

**André Porras**

Mechatronics Engineering Student  
Pontificia Universidad Católica del Perú (PUCP)

Interested in:

- Embedded Systems
- Automation
- Robotics
- Industrial Control