#define _CRT_SECURE_NO_WARNINGS // silence MSVC warnings for strncpy/strcpy
#include <iostream>  // INPUT-OUTPUT STREAM
#include <fstream>   // FILE HANDLING STREAM
#include <windows.h> // CONSOLE COLOR
#include <cstdlib>
#include <cstring>
#include <limits>
#include <string>
#include <iomanip>
using namespace std;

// Color constants
const int COLOR_DEFAULT = 7;
const int COLOR_ERROR = 4;       // Red
const int COLOR_WARNING = 6;     // Yellow
const int COLOR_SUCCESS = 10;    // Green
const int COLOR_INFO = 11;       // Cyan
const int COLOR_LIGHT_YELLOW = 14;
const int COLOR_DARK_GRAY = 8;

// Set console text color (Windows specific)
void setColor(int color) {
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), color);
}

// Clear console screen
void clearScreen() {
    system("cls");
}

// Display ASCII Banner for Airline System
void showBanner() {
    setColor(COLOR_INFO);
    cout <<
        "           _       _ _             _____           _                 \n"
        "     /\\   (_)     | (_)           / ____|         | |                \n"
        "    /  \\   _ _ __ | |_ _ __   ___| (___  _   _ ___| |_ ___ _ __ ___  \n"
        "   / /\\ \\ | | '__|| | | '_ \\ / _ \\\\___ \\| | | / __| __/ _ \\ '_ ` _ \\ \n"
        "  / ____ \\| | |   | | | | | |  __/____) | |_| \\__ \\ ||  __/ | | | | |\n"
        " /_/    \\_\\_|_|   |_|_|_| |_|\\___|_____/ \\__, |___/\\__\\___|_| |_| |_|\n"
        "                                          __/ |                      \n"
        "                                         |___/                       \n";
    setColor(COLOR_LIGHT_YELLOW);
    cout <<
        "  _______ _      _        _     __  __                                   \n"
        " |__   __(_)    | |      | |   |  \\/  |                                  \n"
        "    | |   _  ___| | _____| |_  | \\  / | __ _ _ __   __ _  __ _  ___ _ __ \n"
        "    | |  | |/ __| |/ / _ \\ __| | |\\/| |/ _` | '_ \\ / _` |/ _` |/ _ \\ '__|\n"
        "    | |  | | (__|   <  __/ |_  | |  | | (_| | | | | (_| | (_| |  __/ |   \n"
        "    |_|  |_|\\___|_|\\_\\___|\\__| |_|  |_|\\__,_|_| |_|\\__,_|\\__, |\\___|_|   \n"
        "                                                          __/ |          \n"
        "                                                         |___/           \n";
    setColor(COLOR_DEFAULT);
}

// Field sizes (including the terminating '\0')
const int NAME_LEN = 50;
const int DEST_LEN = 50;
const int FLIGHT_LEN = 20;
const int STATUS_LEN = 20;

// A single airline ticket
struct Ticket {
    int id;
    char passengerName[NAME_LEN];
    char destination[DEST_LEN];
    char flightNo[FLIGHT_LEN];
    char status[STATUS_LEN]; // "Booked" or "Cancelled"
};

const int MAX_TICKETS = 100;
const char* const DATA_FILE = "AirlineData.txt";
Ticket tickets[MAX_TICKETS];
int ticketCount = 0;
int nextId = 1001; // Start IDs at 1001 for realism

// ---------------------------------------------------------------------------
// Helpers
// ---------------------------------------------------------------------------

// Copy a string into a fixed-size buffer without ever overflowing it
void copyTruncated(char* dest, size_t size, const string& src) {
    strncpy(dest, src.c_str(), size - 1);
    dest[size - 1] = '\0';
}

// Lower-case copy of a string (used for case-insensitive comparison)
string toLower(string s) {
    for (size_t i = 0; i < s.size(); i++) {
        if (s[i] >= 'A' && s[i] <= 'Z') s[i] = static_cast<char>(s[i] - 'A' + 'a');
    }
    return s;
}

// Print a prompt and read one trimmed line.
// '|' is replaced because it is the field separator in the save file.
string readLine(const string& prompt) {
    cout << prompt;
    string line;
    if (!getline(cin, line)) {
        exit(0); // input stream closed (Ctrl+Z / Ctrl+D)
    }
    size_t first = line.find_first_not_of(" \t");
    if (first == string::npos) return "";
    size_t last = line.find_last_not_of(" \t");
    line = line.substr(first, last - first + 1);
    for (size_t i = 0; i < line.size(); i++) {
        if (line[i] == '|') line[i] = '-';
    }
    return line;
}

// Read a numeric Ticket ID, re-asking until the input is a number
int readTicketId(const string& prompt) {
    int id;
    cout << prompt;
    while (!(cin >> id)) {
        if (cin.eof()) exit(0);
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter numeric Ticket ID: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    return id;
}

// Index of the ticket with this ID, or -1 if it does not exist
int findTicketIndex(int id) {
    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].id == id) return i;
    }
    return -1;
}

// Print one ticket row (grey for cancelled, green for active)
void printTicketRow(const Ticket& t) {
    if (strcmp(t.status, "Cancelled") == 0)
        setColor(COLOR_DARK_GRAY);
    else
        setColor(COLOR_SUCCESS);

    cout << left << setw(8) << t.id
         << setw(22) << t.passengerName
         << setw(20) << t.destination
         << setw(15) << t.flightNo
         << setw(12) << t.status << endl;
}

// Show the menu options
void showMenu() {
    setColor(COLOR_INFO);
    cout << "    |=========================================|\n";
    setColor(COLOR_DEFAULT);
    cout << "    |---|   AIRLINE TICKET MANAGEMENT   |---|\n";
    cout << "    |---|         Main Dashboard        |---|\n";
    setColor(COLOR_INFO);
    cout << "    |=========================================|\n";
    setColor(COLOR_DEFAULT);
    cout << "|=====================================================|\n";
    setColor(COLOR_INFO);
    cout << "|1. Book New Ticket         |2. View Flight Manifest  |\n";
    setColor(COLOR_DEFAULT);
    cout << "|-----------------------------------------------------|\n";
    setColor(COLOR_INFO);
    cout << "|3. Cancel Ticket           |4. Update Passenger Info |\n";
    setColor(COLOR_DEFAULT);
    cout << "|-----------------------------------------------------|\n";
    setColor(COLOR_INFO);
    cout << "|5. Save Records to File    |6. Load Records from File|\n";
    setColor(COLOR_DEFAULT);
    cout << "|-----------------------------------------------------|\n";
    setColor(COLOR_INFO);
    cout << "|7. Search Passengers       |8. Exit System           |\n";
    setColor(COLOR_DEFAULT);
    cout << "|=====================================================|\n";
    setColor(COLOR_DEFAULT);
    cout << "Enter your choice: ";
}

// Display tickets table
void displayTickets() {
    if (ticketCount == 0) {
        setColor(COLOR_WARNING);
        cout << "\n=====================\n";
        cout << " No tickets found!   \n";
        cout << "=====================\n";
        setColor(COLOR_DEFAULT);
        return;
    }
    setColor(COLOR_INFO);
    cout << "\n================ FLIGHT MANIFEST ================\n";
    cout << left << setw(8) << "Tkt ID" << setw(22) << "Passenger Name"
         << setw(20) << "Destination" << setw(15) << "Flight No."
         << setw(12) << "Status" << endl;
    cout << "------------------------------------------------------------------------------\n";
    for (int i = 0; i < ticketCount; i++) {
        printTicketRow(tickets[i]);
    }
    setColor(COLOR_DEFAULT);
    cout << "------------------------------------------------------------------------------\n";
}

// ---------------------------------------------------------------------------
// Ticket operations
// ---------------------------------------------------------------------------

// Book a new ticket.
// Returns the new Ticket ID (> 0), -1 if the system is full,
// or 0 if the input was invalid or the booking is a duplicate.
int bookTicket() {
    if (ticketCount >= MAX_TICKETS) {
        setColor(COLOR_ERROR);
        cout << "System Full! Cannot book more tickets.\n";
        setColor(COLOR_DEFAULT);
        return -1;
    }

    setColor(COLOR_SUCCESS);
    string name = readLine("\nEnter Passenger Name: ");
    string destination = readLine("Enter Destination (e.g., London, Dubai, New York): ");
    string flightNo = readLine("Enter Flight Number (e.g., PK-701, EK-202): ");

    if (name.empty() || destination.empty() || flightNo.empty()) {
        setColor(COLOR_ERROR);
        cout << "\nName, destination and flight number cannot be empty.\n";
        setColor(COLOR_DEFAULT);
        return 0;
    }
    if (name.size() >= NAME_LEN || destination.size() >= DEST_LEN || flightNo.size() >= FLIGHT_LEN) {
        setColor(COLOR_ERROR);
        cout << "\nInput too long (max " << NAME_LEN - 1 << " characters for name/destination, "
             << FLIGHT_LEN - 1 << " for flight number).\n";
        setColor(COLOR_DEFAULT);
        return 0;
    }

    // Reject the same passenger booked twice on the same flight
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].status, "Booked") == 0 &&
            toLower(tickets[i].passengerName) == toLower(name) &&
            toLower(tickets[i].flightNo) == toLower(flightNo)) {
            setColor(COLOR_ERROR);
            cout << "\nThis passenger already has an active booking on flight " << flightNo << ".\n";
            setColor(COLOR_DEFAULT);
            return 0;
        }
    }

    Ticket newTicket;
    newTicket.id = nextId++;
    copyTruncated(newTicket.passengerName, NAME_LEN, name);
    copyTruncated(newTicket.destination, DEST_LEN, destination);
    copyTruncated(newTicket.flightNo, FLIGHT_LEN, flightNo);
    copyTruncated(newTicket.status, STATUS_LEN, "Booked");
    tickets[ticketCount++] = newTicket;

    setColor(COLOR_LIGHT_YELLOW);
    cout << "\nTicket booked successfully! Ticket ID: " << newTicket.id
         << " Total Bookings: " << ticketCount << endl;
    setColor(COLOR_DEFAULT);
    return newTicket.id;
}

// Cancel a ticket.
// Returns 1 on success, 0 if the ID does not exist, -1 if already cancelled.
int cancelTicket() {
    if (ticketCount == 0) {
        return 0;
    }
    int id = readTicketId("\nEnter Ticket ID to Cancel: ");

    int index = findTicketIndex(id);
    if (index < 0) return 0;
    if (strcmp(tickets[index].status, "Cancelled") == 0) return -1;

    copyTruncated(tickets[index].status, STATUS_LEN, "Cancelled");
    return 1;
}

// Update ticket details (blank input keeps the current value)
bool updateTicket() {
    if (ticketCount == 0) {
        cout << "No tickets available to update.\n";
        return false;
    }

    int id = readTicketId("\nEnter Ticket ID to update: ");
    int index = findTicketIndex(id);
    if (index < 0) {
        cout << "Ticket ID not found.\n";
        return false;
    }
    if (strcmp(tickets[index].status, "Cancelled") == 0) {
        cout << "Cancelled tickets cannot be updated.\n";
        return false;
    }

    setColor(COLOR_SUCCESS);
    cout << "Updating details for Ticket ID: " << id << endl;

    string newName = readLine("Enter new Passenger Name (leave blank to keep current): ");
    string newDest = readLine("Enter new Destination (leave blank to keep current): ");
    string newFlight = readLine("Enter new Flight No (leave blank to keep current): ");

    // Validate everything first so a bad value never half-updates the ticket
    if (newName.size() >= NAME_LEN || newDest.size() >= DEST_LEN || newFlight.size() >= FLIGHT_LEN) {
        setColor(COLOR_ERROR);
        cout << "Input too long. No changes were made.\n";
        setColor(COLOR_DEFAULT);
        return false;
    }

    if (!newName.empty())   copyTruncated(tickets[index].passengerName, NAME_LEN, newName);
    if (!newDest.empty())   copyTruncated(tickets[index].destination, DEST_LEN, newDest);
    if (!newFlight.empty()) copyTruncated(tickets[index].flightNo, FLIGHT_LEN, newFlight);

    setColor(COLOR_LIGHT_YELLOW);
    cout << "Ticket details updated successfully!\n";
    setColor(COLOR_DEFAULT);
    return true;
}

// ---------------------------------------------------------------------------
// File handling
// ---------------------------------------------------------------------------

bool saveRecords() {
    ofstream fout(DATA_FILE);
    if (!fout) {
        cerr << "Error opening file for writing!" << endl;
        return false;
    }

    fout << ticketCount << ' ' << nextId << '\n';

    for (int i = 0; i < ticketCount; ++i) {
        fout << tickets[i].id << ' '
             << tickets[i].passengerName << '|' // pipe separator allows spaces in names
             << tickets[i].destination << '|'
             << tickets[i].flightNo << '|'
             << tickets[i].status << '\n';
    }

    fout.close();
    return !fout.fail();
}

// Load records from file. The data is validated into a temporary array first,
// so a missing, empty or corrupted file never damages the records in memory.
bool loadRecords() {
    ifstream fin(DATA_FILE);
    if (!fin) {
        cerr << "Error opening file for reading!" << endl;
        return false;
    }

    int count = 0;
    int savedNextId = 0;
    if (!(fin >> count >> savedNextId) || count < 0 || count > MAX_TICKETS) {
        cerr << "Data file is empty or corrupted!" << endl;
        return false;
    }
    fin.ignore(numeric_limits<streamsize>::max(), '\n');

    Ticket loaded[MAX_TICKETS];
    int highestId = 0;

    for (int i = 0; i < count; ++i) {
        int id;
        string name, destination, flightNo, status;

        if (!(fin >> id)) {
            cerr << "Data file is corrupted (bad ticket ID)!" << endl;
            return false;
        }
        fin >> ws; // skip the space after the ID

        if (!getline(fin, name, '|') ||
            !getline(fin, destination, '|') ||
            !getline(fin, flightNo, '|') ||
            !getline(fin, status)) {
            cerr << "Data file is corrupted (incomplete record)!" << endl;
            return false;
        }

        if (name.size() >= NAME_LEN || destination.size() >= DEST_LEN ||
            flightNo.size() >= FLIGHT_LEN || status.size() >= STATUS_LEN) {
            cerr << "Data file is corrupted (field too long)!" << endl;
            return false;
        }

        loaded[i].id = id;
        copyTruncated(loaded[i].passengerName, NAME_LEN, name);
        copyTruncated(loaded[i].destination, DEST_LEN, destination);
        copyTruncated(loaded[i].flightNo, FLIGHT_LEN, flightNo);
        copyTruncated(loaded[i].status, STATUS_LEN, status);
        if (id > highestId) highestId = id;
    }

    // Everything was valid: replace the in-memory records
    for (int i = 0; i < count; ++i) {
        tickets[i] = loaded[i];
    }
    ticketCount = count;
    nextId = (savedNextId > highestId) ? savedNextId : highestId + 1;
    if (nextId < 1001) nextId = 1001;
    return true;
}

// ---------------------------------------------------------------------------
// Search
// ---------------------------------------------------------------------------

// Search tickets by passenger name or destination (case-insensitive)
void searchTickets() {
    if (ticketCount == 0) {
        setColor(COLOR_WARNING);
        cout << "\n=====================\n";
        cout << " System is empty!    \n";
        cout << "=====================\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    setColor(COLOR_SUCCESS);
    string searchStr = toLower(readLine("\nEnter Passenger Name or Destination to search: "));

    if (searchStr.empty()) {
        setColor(COLOR_WARNING);
        cout << "Search term cannot be empty.\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    setColor(COLOR_INFO);
    cout << "\n================ SEARCH RESULTS ================\n";
    cout << left << setw(8) << "Tkt ID" << setw(22) << "Passenger Name"
         << setw(20) << "Destination" << setw(15) << "Flight No."
         << setw(12) << "Status" << endl;
    cout << "------------------------------------------------------------------------------\n";
    bool found = false;

    for (int i = 0; i < ticketCount; i++) {
        string nameStr = toLower(tickets[i].passengerName);
        string destStr = toLower(tickets[i].destination);

        if (nameStr.find(searchStr) != string::npos ||
            destStr.find(searchStr) != string::npos) {
            found = true;
            printTicketRow(tickets[i]);
        }
    }

    if (!found) {
        setColor(COLOR_WARNING);
        cout << "No tickets found matching criteria.\n";
    }
    setColor(COLOR_DEFAULT);
    cout << "------------------------------------------------------------------------------\n";
}

// ---------------------------------------------------------------------------
// UI helpers
// ---------------------------------------------------------------------------

// Display a notification message below the menu
void displayMessage(const string& message) {
    setColor(COLOR_DEFAULT);
    cout << "     ===========================\n";
    setColor(COLOR_INFO);
    cout << "     |   SYSTEM NOTIFICATION:  |\n";
    cout << "     |                         |";
    setColor(COLOR_INFO);
    cout << "\n================================================\n";
    cout << "|                                               |\n";
    setColor(COLOR_LIGHT_YELLOW);
    cout << " " << message << "\n";
    setColor(COLOR_INFO);
    cout << "|                                               |\n";
    cout << "=================================================\n";
    setColor(COLOR_DEFAULT);
}

// Clear the console and show the banner again
void clearAndShowBanner() {
    clearScreen();
    showBanner();
}

int main() {
    int choice;
    int result;
    bool success;
    clearScreen();
    showBanner();

    while (true) {
        showMenu();
        while (!(cin >> choice)) {
            if (cin.eof()) return 0;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            setColor(COLOR_ERROR);
            cout << "Invalid input. Please enter a number between 1 and 8: ";
            setColor(COLOR_DEFAULT);
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');

        clearAndShowBanner();

        switch (choice) {
            case 1: // Book Ticket
                result = bookTicket();
                if (result > 0) {
                    displayMessage("Ticket booked successfully!");
                } else if (result == -1) {
                    displayMessage("Failed: System full");
                } else {
                    displayMessage("Failed: Invalid or duplicate booking.");
                }
                break;

            case 2: // View Manifest
                displayTickets();
                break;

            case 3: // Cancel Ticket
                if (ticketCount == 0) {
                    displayMessage("No tickets to cancel.");
                    break;
                }

                displayTickets();          // Show all tickets first
                result = cancelTicket();   // Then ask for ID
                if (result == 1)
                    displayMessage("Ticket marked as CANCELLED.");
                else if (result == -1)
                    displayMessage("This ticket is already cancelled.");
                else
                    displayMessage("Failed to cancel. Invalid ID.");
                break;

            case 4: // Update Info
                success = updateTicket();
                if (success) {
                    displayMessage("Passenger info updated.");
                } else {
                    displayMessage("Failed to update info.");
                }
                break;

            case 5: // Save Records
                success = saveRecords();
                if (success)
                    displayMessage("Records saved to AirlineData.txt successfully.");
                else
                    displayMessage("Error saving records.");
                break;

            case 6: // Load Records
                success = loadRecords();
                if (success) {
                    displayMessage("Records loaded successfully.");
                    displayTickets(); // Show the loaded data
                } else {
                    displayMessage("Error: Could not load data (file missing or invalid).");
                }
                break;

            case 7: // Search
                searchTickets();
                break;

            case 8: // Exit
                setColor(COLOR_SUCCESS);
                cout << "\nExiting Airline System... Have a safe flight!\n";
                setColor(COLOR_DEFAULT);
                return 0;

            default:
                setColor(COLOR_ERROR);
                cout << "Invalid choice. Please select between 1 and 8.\n";
                setColor(COLOR_DEFAULT);
                break;
        }
    }

    return 0;
}
