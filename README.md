# CO3009 Course Project — Two-Road Traffic Light System

**Course:** Microprocessors – Microcontrollers (CO3009) — Semester 1, 2026–2027  
**Board:** XNUCLEO-F103RB (`STM32F103RB`)

## Group Members
| No. | Full Name | Student ID | GitHub Account |
|-----|-----------|------------|----------------|
| 1   | [Name 1]  | [ID 1]     | [@user1]       |
| 2   | [Name 2]  | [ID 2]     | [@user2]       |
| 3   | [Name 3]  | [ID 3]     | [@user3]       |

---

## Features
- **O(1) Cooperative Scheduler:** `SCH_Init`, `SCH_Add_Task`, `SCH_Delete_Task`, `SCH_Update` (O(1)), `SCH_Dispatch_Tasks`, supporting periodic and one-shot tasks.
- **Automatic Mode (`fsm_automatic`):** Cycles `RED1–GREEN2` → `RED1–AMBER2` → `GREEN1–RED2` → `AMBER1–RED2` using software timers.
- **Manual Mode (`fsm_manual`):** Changes light states via push buttons with safe transitions (never both roads Green).
- **Timing Adjustment Mode (`fsm_tuning`):** Adjusts `RED`, `GREEN`, `AMBER` durations via push buttons, validates constraints (`T_RED == T_GREEN + T_AMBER`), and displays values on LCD.
- **Environment Display (`dht20` + `lcd`):** Reads temperature and humidity from DHT20 over I2C1 and displays them periodically on the LCD.

---

## Folder Structure
```text
hk261/
├── .gitignore
├── README.md
└── Core/
    ├── Inc/
    │   ├── global.h
    │   ├── scheduler.h
    │   ├── software_timer.h
    │   ├── button.h
    │   ├── traffic_light.h
    │   ├── dht20.h
    │   ├── lcd.h
    │   ├── fsm_automatic.h
    │   ├── fsm_manual.h
    │   └── fsm_tuning.h
    └── Src/
        ├── global.c
        ├── scheduler.c
        ├── software_timer.c
        ├── button.c
        ├── traffic_light.c
        ├── dht20.c
        ├── lcd.c
        ├── fsm_automatic.c
        ├── fsm_manual.c
        └── fsm_tuning.c
```

---

## Hardware & Pin Mapping
| Device | Arduino Pin | STM32 Pin | Mode | User Label |
|--------|-------------|-----------|------|------------|
| Traffic Light 1 | D3 – D4 | `[Pxx]` | Output Push-Pull | `TL1_A`, `TL1_B` |
| Traffic Light 2 | D5 – D6 | `[Pxx]` | Output Push-Pull | `TL2_A`, `TL2_B` |
| Button Module 1 | D7 – D8 | `[Pxx]` | Input | `BTN_0`, `BTN_1` |
| Button Module 2 | D9 – D10 | `[Pxx]` | Input | `BTN_2`, `BTN_3` |
| DHT20 & LCD | I2C1 (Red slot) | `PB8` (SCL), `PB9` (SDA) | I2C | — |
| Scheduler Tick | TIM2 | Internal | Timer Interrupt (10 ms) | — |

---

## How to Build and Flash
1. Open **STM32CubeIDE** and create/import the project for board **NUCLEO-F103RB** (`STM32F103RB`).
2. In `.ioc`:
   - Set **System Core → SYS → Debug = Serial Wire**.
   - Configure GPIO pins (`TL1_A/B`, `TL2_A/B`, `BTN_0..3`), **I2C1**, and **TIM2** (10 ms interrupt enabled in NVIC).
   - Copy/link `Core/Inc/` and `Core/Src/` from this repository.
3. Build the project (**Project → Build Project**).
4. Connect the XNUCLEO-F103RB board via USB and click **Run / Debug** to flash.

---

## How to Operate
- **BTN_0 (Mode):** Switch between `AUTO` → `MANUAL` → `TUNING` → `AUTO`.
- **BTN_1 (Select / Next):**
  - In `MANUAL`: Advance to the next safe traffic phase.
  - In `TUNING`: Cycle `RED` → `GREEN` → `AMBER` → `VALIDATE/SAVE`.
- **BTN_2 (+1s) / BTN_3 (-1s):** Adjust the selected duration in `TUNING` mode (`1..99` s).
