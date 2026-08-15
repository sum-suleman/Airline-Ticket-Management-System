# Airline Ticket Management System

A C++ console-based airline ticket booking system featuring a styled terminal interface, real-time flight manifest tracking, and persistent file handling.

## Overview

This project simulates a basic airline reservation system through a command-line interface. It supports ticket issuance, cancellation, search, and record persistence, making it a practical demonstration of file handling, data structures, and console UI design in C++.

## Features

- **Ticket Booking**: Issue new passenger tickets with auto-generated Ticket IDs (starting at `1001`).
- **Flight Manifest**: Display formatted, real-time manifest tables highlighting booked and cancelled records.
- **Update and Cancellation**: Modify passenger details or update reservation status.
- **Search**: Look up existing reservations by passenger name or destination.
- **File Persistence**: Save and retrieve ticket data from `AirlineData.txt` for continuous session tracking.

## Tech Stack

- **Language**: C++ (C++11 or higher)
- **Target OS**: Windows (uses `windows.h` for console styling and screen refresh)
- **Compilers**: MinGW, GCC, or MSVC

## Getting Started

### Prerequisites

- A C++ compiler supporting C++11 (MinGW, GCC, or MSVC)
- Windows OS (required for console coloring via `windows.h`)

### Installation and Usage

1. Clone the repository:
   ```bash
   git clone https://github.com/mr-sulemanx/Airline-Ticket-Management-System.git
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

All ticket records are written to and read from `AirlineData.txt`, allowing data to persist between sessions.

## License

This project is licensed under the terms specified in the [LICENSE](LICENSE) file.
