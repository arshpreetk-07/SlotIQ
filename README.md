# SLOT IQ 🚗

### Smart Campus Parking & Conflict Prevention System

**Team:** Prompt Pirates  
**Batch:** B18  
**Team Number:** B18-T03  
**Language:** C Programming

---

## 📌 Problem Statement

Managing campus parking becomes difficult when parking spaces are limited, vehicles block one another, and drivers stay longer than their expected parking duration.

**SLOT IQ** is a menu-driven Smart Campus Parking Management System developed in C. Along with handling vehicle entry, exit, parking availability, and billing, SLOT IQ introduces intelligent parking rules designed to reduce parking conflicts.

Instead of simply assigning the first available slot, SLOT IQ considers parking layout and expected exit times while allocating tandem parking spaces.

---

## 🎯 Objectives

The objectives of SLOT IQ are to:

- Manage vehicle entry and exit efficiently.
- Automatically allocate available parking slots.
- Prevent duplicate vehicle entries.
- Detect when the parking area has no suitable slot available.
- Calculate parking charges based on actual parking duration.
- Preserve parking records using file handling.
- Reduce blocking conflicts using expected departure times.
- Detect vehicles that exceed their expected exit time.
- Assist users when a parked vehicle is blocked.

---

# ⭐ Key Features

## 1. Smart Vehicle Entry

SLOT IQ records:

- Vehicle registration number
- Entry time
- Expected exit time
- Allocated parking slot

Time can be entered in user-friendly `HH:MM` format.

---

## 2. Smart Conflict-Aware Slot Allocation ⭐

This is one of the main features that differentiates SLOT IQ from a basic parking management system.

The parking area contains both **independent** and **tandem** parking spaces.

### Parking Layout

- Slots 1 and 2 → Tandem pair
- Slots 3 and 4 → Tandem pair
- Slots 5–10 → Independent parking

In tandem parking:

- Slot 2 can block Slot 1.
- Slot 4 can block Slot 3.

SLOT IQ first prefers independent parking spaces.

When tandem parking is required, expected departure times are considered before assigning an outer parking position.

An outer vehicle is allowed behind an inner vehicle only when the arrangement satisfies the system's conflict-prevention rules.

---

## 3. Overstay Detection ⏰

Each vehicle provides an expected exit time when entering.

If its actual exit occurs after that time, SLOT IQ generates an **Overstay Alert**.

Example:

```text
===== OVERSTAY ALERT =====
Vehicle: UK07AB1234
Expected Exit: 15:00
Actual Exit: 17:30
Overstay Duration: 2 hours 30 minutes
```

Overstay information is also used by the parking and rescue logic.

---

## 4. Blocked Vehicle Rescue 🚨

If an inner vehicle attempts to leave while its corresponding outer parking slot is occupied, SLOT IQ identifies the blocking vehicle.

Example:

```text
===== RESCUE REPORT =====

WARNING: EXIT BLOCKED!

Blocking Vehicle: UK07CD5678
Blocking Slot: 2

Suggested Action:
Move the blocking vehicle first.
```

If the blocking vehicle has already exceeded its expected exit time, SLOT IQ can additionally identify it as an **overstaying blocker**.

---

## 5. Duplicate Vehicle Detection

A vehicle that is already inside the parking area cannot enter again.

SLOT IQ searches existing parking records before accepting a new vehicle.

---

## 6. Vehicle Search 🔎

Users can search for a currently parked vehicle using its registration number and view its parking information.

---

## 7. Parking Dashboard

The dashboard provides an overview of the parking area and helps the operator identify occupied and available parking spaces.

---

## 8. Parking Fee & Receipt 💰

When a vehicle exits:

1. SLOT IQ calculates its actual parking duration.
2. The billing module calculates the applicable parking fee.
3. A parking receipt is displayed.
4. Total revenue is updated.
5. The parking slot becomes available again.

---

## 9. Persistent Data Using File Handling 💾

SLOT IQ uses file handling so parking information is not lost when the program closes.

The system saves and reloads parking information when required.

This allows currently parked vehicles and relevant system statistics to remain available after restarting the application.

---

# 🧠 How SLOT IQ Works

```text
START
  |
Load Saved Parking Data
  |
Display Main Menu
  |
  +--> Vehicle Entry
  |       |
  |       +--> Check Duplicate
  |       |
  |       +--> Read Entry & Expected Exit Time
  |       |
  |       +--> Find Smart Parking Slot
  |       |
  |       +--> Check Conflict Rules
  |       |
  |       +--> Allocate Slot
  |       |
  |       +--> Save Data
  |
  +--> Vehicle Exit
  |       |
  |       +--> Find Vehicle
  |       |
  |       +--> Check Blocking Vehicle
  |       |
  |       +--> Check Overstay
  |       |
  |       +--> Calculate Duration & Fee
  |       |
  |       +--> Generate Receipt
  |       |
  |       +--> Release Slot
  |
  +--> Dashboard / Search
  |
  +--> Blocked Vehicle Rescue
  |
  +--> Revenue Report
  |
  +--> Save Data
  |
  +--> Exit
```

---

# 💻 C Programming Concepts Used

SLOT IQ demonstrates several fundamental C programming concepts:

- Variables and data types
- Conditional statements
- Loops
- Arrays
- Strings
- Structures
- Functions
- Header files
- Modular programming
- File handling
- Input validation

### Structure

Vehicle information is stored using a `Vehicle` structure containing details such as:

- Vehicle number
- Slot number
- Occupancy status
- Entry time
- Expected exit time

---

# 📁 Project Structure

```text
SlotIQ/
│
├── main.c
├── parking.c
├── parking.h
├── billing.c
├── dashboard.c
├── rescue.c
├── filehandling.c
├── README.md
└── .gitignore
```

Generated data files and compiled executables are excluded from Git using `.gitignore`.

---

# ⚙️ Compilation

Compile all modules together using GCC:

```bash
gcc -Wall -Wextra main.c parking.c billing.c dashboard.c rescue.c filehandling.c -o slotiq
```

### macOS / Linux

```bash
./slotiq
```

### Windows

```text
slotiq.exe
```

---

# 🧪 Sample Test Cases

| Test Case | Input / Situation | Expected Result |
|---|---|---|
| Normal vehicle entry | Valid registration and time | Vehicle successfully parked |
| Duplicate vehicle | Same registration entered again | Entry rejected |
| Invalid time | `25:70` | Invalid time rejected |
| Vehicle search | Existing registration | Vehicle details displayed |
| Unknown vehicle | Registration not present | Vehicle not found |
| No suitable slot | All eligible spaces unavailable | Entry rejected |
| Safe tandem allocation | Outer vehicle leaves before inner vehicle | Tandem parking permitted |
| Unsafe tandem allocation | Potential departure conflict | Slot not allocated |
| Blocked exit | Outer tandem slot occupied | Exit blocked |
| Overstay | Actual exit later than expected | Overstay alert displayed |
| File persistence | Restart application | Saved parking data restored |

---

# 🏆 What Makes SLOT IQ Different?

A conventional parking program mainly records vehicle entry, exit, and parking fees.

SLOT IQ adds a connected decision-making system:

### **PREVENT → DETECT → ASSIST**

**PREVENT**  
Smart allocation attempts to reduce parking conflicts before assigning tandem spaces.

**DETECT**  
Overstay detection identifies when expected parking duration has been exceeded.

**ASSIST**  
Blocked Vehicle Rescue identifies the vehicle preventing another vehicle from exiting.

This allows SLOT IQ to go beyond basic parking record management and demonstrate rule-based parking decisions using fundamental C programming concepts.

---

# 👥 Team Prompt Pirates

| Team Member | Primary Contribution |
|---|---|
| Arshpreet Kaur | Core parking system, smart allocation, integration |
| Raima Maurya | Billing and file handling |
| Mahi Trada | Dashboard and blocked vehicle rescue |

All team members participated in testing, integration, debugging, documentation, and understanding the complete program.

---

# 🚀 Future Scope

SLOT IQ can be extended in the future with:

- Sensor-based real-time parking detection
- Automatic number plate recognition
- Mobile parking reservations
- Live notifications for overstaying vehicles
- Larger dynamic parking layouts
- Database integration
- Automated entry and exit barriers

These features are future possibilities and are not part of the current C prototype.

---

## Conclusion

SLOT IQ demonstrates how fundamental C programming concepts can be combined to solve a practical campus parking problem.

By combining parking management with conflict-aware allocation, overstay detection, blocked-vehicle assistance, billing, and persistent data storage, the project provides a structured and practical simulation of a smarter campus parking system.

**Developed by Team Prompt Pirates 🏴‍☠️**