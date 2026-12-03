# Airline Ticket Management System

A C++ console-based airline ticket booking system featuring a styled terminal interface, real-time flight manifest tracking, and persistent file handling.

## Overview

This project simulates a basic airline reservation system through a command-line interface. It supports ticket issuance, cancellation, search, and record persistence, making it a practical demonstration of file handling, data structures, and console UI design in C++.

## Features

- **Ticket Booking**: Issue new passenger tickets with auto-generated Ticket IDs (starting at `1001`). Empty fields, over-long input, and duplicate bookings for the same passenger on the same flight are rejected.
- **Flight Manifest**: Display formatted, real-time manifest tables highlighting booked and cancelled records.
- **Update and Cancellation**: Modify passenger details (leave a field blank to keep it) or cancel a reservation. Already-cancelled tickets cannot be cancelled or edited again.
- **Search**: Look up existing reservations by passenger name or destination (case-insensitive).
- **File Persistence**: Save and retrieve ticket data from `AirlineData.txt`. Loading validates the file first, so a missing or corrupted file never overwrites the records in memory.

## Tech Stack

- **Language**: C++ (C++11 or higher)
- **Target OS**: Windows (uses `windows.h` for console styling and screen refresh)
- **Compilers**: MinGW (g++) or MSVC

## Getting Started

### Prerequisites

- A C++ compiler supporting C++11 (MinGW or MSVC)
- Windows OS (required for console coloring via `windows.h`)

### Installation and Usage

1. Clone the repository:
   ```bash
   git clone https://github.com/sum-suleman/Airline-Ticket-Management-System.git
   cd Airline-Ticket-Management-System
   ```

2. Compile the source file:
   ```bash
   g++ "Airline Ticket Management.cpp" -o AirlineTicketSystem
   ```

3. Run the program:
   ```bash
   ./AirlineTicketSystem.exe
   ```

## Data Persistence

Ticket records are written to `AirlineData.txt` when you choose **Save Records to File** (option 5) and read back with **Load Records from File** (option 6). The file is created automatically on the first save and is excluded from version control.

## License

This project is licensed under the terms specified in the [LICENSE](LICENSE) file.
