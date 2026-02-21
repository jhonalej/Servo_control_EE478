# Frogger Game Implementation on Zybo Z7  
EE379 – Embedded Systems  
University at Buffalo – Spring 2024  

## 1. Overview

This project implements a Frogger-style game on the Zybo Z7 embedded development platform using C++. The system integrates interrupt-driven input handling, real-time graphics rendering, collision detection, timer-based game logic, and hardware-level interaction with onboard peripherals.

The objective of the game is to guide the frog across vehicular traffic and water hazards to reach the final base while avoiding collisions and time expiration.

The implementation demonstrates structured embedded software design, hardware interrupt configuration, and real-time graphical updates on an LCD interface.

---

## 2. Hardware Platform

- Zybo Z7 Development Board  
- MTDS Pmod LCD Display  
- LPC1768 MCU (display subsystem)  
- Onboard Push Buttons (BTN_0 – BTN_3)  
- Onboard LEDs (life indicators)  

The push buttons are configured as interrupt sources for directional control. The LCD is used for rendering all graphical objects. Onboard LEDs provide a visual indication of remaining lives.

---

## 3. Software Architecture

The system is interrupt-driven and organized around a state-based main loop.

### 3.1 Game States

The main control flow operates within an infinite loop and transitions between three states:

| State Value | Description          |
|------------|----------------------|
| 0          | Active gameplay      |
| 1          | Loss state           |
| 2          | Win state            |

Each state renders a dedicated screen and manages transitions based on user interaction or game conditions.

---

## 4. Core System Components

### 4.1 Interrupt Handling

- `InitIntrSystem(XScuGic *intcInstancePtr)`  
  Initializes and configures the interrupt controller.

- `InterruptHandler(void *instancePointer)`  
  Determines which button was pressed and updates the frog movement direction variable. If no button is pressed, movement is halted.

- `TimerInterruptHandler(void *userParam, u8 TmCtrNumber)`  
  Triggered once per second to decrement the game timer.

The use of interrupts ensures responsive user input and precise timer control without blocking the main game loop.

---

### 4.2 Rendering Layer

Rendering is performed using functions from the MYDISP library.

- `shapeBase(int cx, int cy, int w, int h)`  
  Draws rectangular objects such as logs, trucks, and background elements.

- `Shape(int cx, int cy, int w)`  
  Draws square objects such as the frog and cars.

- `DrawTimer()`  
  Displays the countdown timer on the LCD using formatted string conversion.

All objects are redrawn continuously to simulate motion. Shadow rendering is used to reduce flicker artifacts and maintain visual continuity.

---

### 4.3 Frog Control Logic

- `MoveFrog(int dir, int &live)`  
  Updates frog position based on directional input.  
  Enforces boundary constraints to prevent out-of-bounds rendering.  
  Increments score when advancing upward.

- `ResetFrog(int &live)`  
  Restores frog to initial position following collision or water failure.

Frog movement occurs in fixed increments to maintain grid alignment.

---

### 4.4 Vehicle Movement

- `MoveCarleft_right(...)`
- `MoveCarRight_left(...)`
- `MoveTruck(...)`

Each vehicle type:
- Moves at a defined speed
- Wraps to the opposite side upon exiting the screen
- Invokes collision detection during motion updates

Shadow rendering is applied to prevent visible blinking when the frog overlaps moving objects.

---

### 4.5 Log and Water Mechanics

- `MoveLog_left(...)`
- `MoveLog_right(...)`
- `MoveFrogWithLog_left(...)`
- `MoveFrogWithLog_right(...)`

If the frog is positioned on a log, it inherits the log's velocity.  
If positioned over water without a supporting log, the frog is reset.

This logic required precise coordinate comparison and synchronization between object motion and frog position updates.

---

### 4.6 Collision Detection

- `Collision(int cx_car, int cy_car, int w_car, int &live)`

Collision detection is implemented using coordinate overlap checks between the frog and vehicles. Upon detection, the frog is reset and life count is updated.

---

## 5. Game Flow

### 5.1 Initialization
- Interrupt system initialized  
- LCD display initialized  
- Welcome screen rendered  

### 5.2 Active Gameplay (State 0)
- Background rendered  
- Score displayed (bottom-left)  
- Timer displayed (top-right)  
- Vehicles and logs updated continuously  
- Frog movement processed via interrupts  
- Lives monitored using LEDs  

### 5.3 Loss State (State 1)
Triggered when:
- Timer reaches zero  
- All lives are lost  

The screen turns red. Touch input resets the game.

### 5.4 Win State (State 2)
Triggered when:
- Frog reaches final base  

The screen turns green. Touch input resets the game.

---

## 6. Life and Timer Management

- Three lives are available at game start.
- LEDs indicate remaining lives.
- Timer decrements once per second.
- Game transitions to loss state when:
  - `lives == 0`
  - `timer == 0`

---

## 7. Testing and Verification

Testing was conducted incrementally:

1. Verified display initialization and button interrupts.
2. Confirmed frog boundary enforcement.
3. Validated vehicle motion and screen wrapping.
4. Verified collision detection behavior.
5. Implemented and tested log transport behavior.
6. Validated life decrement and LED updates.
7. Confirmed win and loss state transitions.

Special attention was given to synchronization between object rendering and frog movement to prevent graphical artifacts and logic inconsistencies.

---

## 8. Technical Concepts Demonstrated

- Interrupt-driven embedded system design  
- Real-time graphics rendering  
- Finite state machine implementation  
- Collision detection via coordinate overlap  
- Timer-based event handling  
- Hardware/software integration on FPGA-based platform  
- Structured C++ embedded development  

---

## 9. Authors

Jhon Ramirez  
Jenny Zhu  

EE379 – Embedded Systems  
University at Buffalo – Spring 2024  