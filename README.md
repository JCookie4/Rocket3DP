![Rocket3DP](images/banner.jpg)

<p align="center">
  <b>3D printed model rockets, a launch pad, and an Arduino launch controller with its own case.</b>
</p>

<p align="center">
  <a href="#the-real-thing">Photos</a> ·
  <a href="#rocket-v4">Rocket v4</a> ·
  <a href="#smaller-rocket">Smaller rocket</a> ·
  <a href="#print-it">Print it</a> ·
  <a href="#launch-controller">Controller</a> ·
  <a href="#safety">Safety</a>
</p>

---

## The real thing

| ![Rockets on the launch pad](images/photo-rockets.jpg) | ![Launch controller](images/photo-controller.jpg) |
|:---:|:---:|
| Rockets on the pad | The controller: ARM, LAUNCH, STOP |

## Rocket v4

<p align="center"><img src="images/rocket-v4.png" alt="Rocket v4: nose cone, body with fins and guide ring, motor mount" width="520"></p>

> [!WARNING]
> **Don't fly this on an A8-3 yet. It is probably too heavy.** Estes rates the A8-3 for a maximum liftoff weight of 85 g (3 oz), motor included. These parts would be about 190 g if printed solid in PLA. A normal print weighs less, so weigh yours.
>
> **It needs a bigger motor mount to take a bigger motor.** The current mount is for 18 mm motors. A 24 mm mount (C11 / D12 size) is the natural next step, and has to fit inside the 27.6 mm body. Check the new motor's maximum liftoff weight too.

About **28 cm** tall assembled.

| File | Qty | Size (mm) | Orientation in the file |
|---|:---:|---|---|
| [rocketv4_body.stl](models/rocketv4_body.stl) | 1 | 120 × 120 × 185 | Coupler end down (use supports) |
| [rocketv4_nose.stl](models/rocketv4_nose.stl) | 1 | 38 × 38 × 124 | Open end down |
| [rocketv4_motor_mount.stl](models/rocketv4_motor_mount.stl) | 1 | 27 × 27 × 76 | Upright |

[rocketv4_original.stl](models/rocketv4_original.stl) is the untouched design export. In the print files the guide ring has been moved against the body wall, between two fins. In the original it sits about 26 mm out from the body, so it would print as a loose piece.

## Smaller rocket

<p align="center"><img src="images/turntable.gif" alt="Rocket on the launch pad, rotating" width="640"></p>

<p align="center"><img src="images/exploded-view.png" alt="Exploded view: nose cone, body with fins, motor mount" width="520"></p>

Assembled, the rocket in these files is about **23 cm** tall.

## Print it

![All printable parts](images/parts.png)

All files are in millimetres. GitHub shows a 3D preview when you click one.

| File | Qty | Size (mm) | Orientation in the file |
|---|:---:|---|---|
| [rocket_body.stl](models/rocket_body.stl) | 1 | 80 × 80 × 165 | Coupler end down |
| [rocket_nose.stl](models/rocket_nose.stl) | 1 | 34 × 34 × 89 | Open end down |
| [motor_mount.stl](models/motor_mount.stl) | 1 | 27 × 27 × 76 | Upright, 18 mm bore |
| [launchpad_hub.stl](models/launchpad_hub.stl) | 1 | 202 × 202 × 38 | Flat |
| [launchpad_leg_print4.stl](models/launchpad_leg_print4.stl) | **4** | 146 × 54 × 20 | On its side |

[launchpad_assembled_preview.stl](models/launchpad_assembled_preview.stl) shows the whole pad (450 mm across). It is for looking at, not printing.

**Assembly**

1. Slide the motor mount into the tail of the body and glue it.
2. Fit the nose cone onto the coupler. It must come off freely, so don't glue it.
3. Push the four legs into the sockets on the hub.
4. Put the launch rod in the hole in the hub.

## Launch controller

Code: [firmware/RocketController/RocketController.ino](firmware/RocketController/RocketController.ino) (Arduino Uno)

### Case

<p align="center"><img src="images/controller-case.png" alt="Controller case: lid lifted off the box" width="520"></p>

| File | Qty | Size (mm) | Orientation in the file |
|---|:---:|---|---|
| [controller_box.stl](models/controller_box.stl) | 1 | 75 × 95 × 32 | Floor down |
| [controller_lid.stl](models/controller_lid.stl) | 1 | 75 × 95 × 3 | Outer face down |

The lid has holes for the buzzer and four LEDs, plus a slot for the three buttons. The button labels in the photo are not part of these files.

### Wiring

| Part | Arduino pin |
|---|:---:|
| Red LED | 13 |
| Yellow LED 1 | 12 |
| Yellow LED 2 | 11 |
| Green LED | 10 |
| ARM button (to GND) | 9 |
| STOP button (to GND) | 7 |
| LAUNCH button (to GND) | 6 |
| Buzzer | 5 |
| Ignition output | 4 |

Give each LED a resistor. Pin 4 is only a **signal**: it must switch a relay or MOSFET circuit with its own power. Never connect an igniter straight to the Arduino.

### How it works

```mermaid
stateDiagram-v2
    [*] --> IDLE
    IDLE --> ARMED: ARM
    ARMED --> IDLE: STOP
    ARMED --> COUNTDOWN: LAUNCH
    COUNTDOWN --> FIRING: 10 seconds
    COUNTDOWN --> ABORTED: STOP
    FIRING --> LAUNCHED: 5 seconds
    FIRING --> ABORTED: STOP
```

| State | Lights | Sound |
|---|---|---|
| Idle | All four on | Silent |
| Armed | Yellows and green blink | One beep |
| Countdown | Yellow on, yellow flashing | Two-tone beeps, fast for the last 3 seconds |
| Firing | Yellows | Silent |
| Launched | Green flashes | Rising launch sound |
| Aborted | Red flashes | Low tone |

After a launch or an abort, press the Arduino's reset button.

### Upload

Open `RocketController.ino` in the Arduino IDE, choose **Arduino Uno** and the right port, then click **Upload**. Test with the igniter circuit disconnected first.

## Safety

This is a hobby project, so follow the [NAR Model Rocket Safety Code](https://nar.org/ModelRocketSafetyCode). In short:

- Use commercial model rocket motors and electric igniters only.
- Fit a physical safety key or switch in series with the launch circuit. The ARM button is software and does not replace it.
- After a misfire, remove the key or disconnect the battery and wait 60 seconds before going near.
- Stand at least 15 ft (5 m) back for D motors and smaller.
- Check that your rocket has a recovery system before flying it. Rocket v4 has a guide ring for the launch rod; the smaller rocket has none, so add one before flying it.

## Repository layout

```
Rocket3DP/
├── firmware/RocketController/   Arduino sketch
├── models/                      STL files
└── images/                      Photos and renders
```
