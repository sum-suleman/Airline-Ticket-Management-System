#include <iostream> //INPUT-OUTPUT STREAM
#include <fstream> //FILE HANDLING STREAM
#include <windows.h> //CONSOLE COLOR 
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

// Ticket structure (Replaced Device)
struct Ticket {
    int id;
    char passengerName[50]; // Replaces Name
    char destination[50];   // Replaces Type
    char flightNo[20];      // Replaces Serial
    char status[20];        // "Booked", "Cancelled", "Checked-In"
};

const int MAX_TICKETS = 100;
Ticket tickets[MAX_TICKETS]; // Replaces inventory[]
int ticketCount = 0;
int nextId = 1001; // Start IDs at 1001 for realism

// Show the menu options
void showMenu() {
    setColor(COLOR_INFO);
    cout << "    |=========================================|\n";
    setColor(COLOR_DEFAULT);
    cout << "    |---|   AIRLINE TICKET MANAGMENT    |---|\n";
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
        setColor(COLOR_WARNING);  // Yellow warning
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
    setColor(COLOR_DEFAULT);
    for (int i = 0; i < ticketCount; i++) {
        if (strcmp(tickets[i].status, "Cancelled") == 0)
            setColor(COLOR_DARK_GRAY); // Dark gray for cancelled
        else
            setColor(COLOR_SUCCESS); // Light green for booked
        
        cout << left << setw(8) << tickets[i].id
             << setw(22) << tickets[i].passengerName
             << setw(20) << tickets[i].destination
             << setw(15) << tickets[i].flightNo
             << setw(12) << tickets[i].status << endl;
    }
    setColor(COLOR_DEFAULT);
    cout << "------------------------------------------------------------------------------\n";
}

// Book a new ticket (Replaces addDevice)
int bookTicket() {
    if (ticketCount >= MAX_TICKETS) {
        setColor(COLOR_ERROR);  // Red error
        cout << "System Full! Cannot book more tickets.\n";
        setColor(COLOR_DEFAULT);
        return -1;  // Indicate failure
    }

    Ticket newTicket;
    newTicket.id = nextId++;

    setColor(COLOR_SUCCESS);  // Green prompt
    cout << "\nEnter Passenger Name: ";
    cin.ignore(numeric_limits<streamsize>::max(),'\n');
    cin.getline(newTicket.passengerName, 50);
    
    cout << "Enter Destination (e.g., London, Dubai, New York): ";
    cin.getline(newTicket.destination, 50);

    cout << "Enter Flight Number (e.g., PK-701, EK-202): ";
    cin.getline(newTicket.flightNo, 20);

    strcpy(newTicket.status, "Booked");
    tickets[ticketCount++] = newTicket;

    setColor(COLOR_LIGHT_YELLOW);  // light Yellow confirmation
    cout << "\nTicket booked successfully! Ticket ID: " << newTicket.id << " Total Bookings: " << ticketCount << endl;
    setColor(COLOR_DEFAULT);
    return newTicket.id;  // Return ID as success signal
}

// Cancel a ticket (Replaces markRetired)
bool cancelTicket() {
    if (ticketCount == 0) {
        return false;
    }
    int id;
    cout << "\nEnter Ticket ID to Cancel: ";
    while (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter numeric Ticket ID: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].id == id) {
            strcpy(tickets[i].status, "Cancelled");
            return true;
        }
    }
    return false;
}

// Update ticket details (Replaces updateDevice)
bool updateTicket() {
    if (ticketCount == 0) {
        cout << "No tickets available to update.\n";
        return false;
    }

    int id;
    cout << "\nEnter Ticket ID to update: ";
    while (!(cin >> id)) {
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Invalid input. Enter numeric Ticket ID: ";
    }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    for (int i = 0; i < ticketCount; i++) {
        if (tickets[i].id == id) {
            setColor(COLOR_SUCCESS);  // Green prompt
            cout << "Updating details for Ticket ID: " << id << endl;

            cout << "Enter new Passenger Name (leave blank to keep current): ";
            char newName[50];
            cin.getline(newName, 50);
            if (strlen(newName) > 0) {
                strcpy(tickets[i].passengerName, newName);
            }

            cout << "Enter new Destination (leave blank to keep current): ";
            char newDest[50];
            cin.getline(newDest, 50);
            if (strlen(newDest) > 0) {
                strcpy(tickets[i].destination, newDest);
            }

            cout << "Enter new Flight No (leave blank to keep current): ";
            char newFlight[20];
            cin.getline(newFlight, 50);
            if (strlen(newFlight) > 0) {
                strcpy(tickets[i].flightNo, newFlight);
            }

            setColor(COLOR_LIGHT_YELLOW);  // light Yellow confirmation
            cout << "Ticket details updated successfully!\n";
            setColor(COLOR_DEFAULT);
            return true;
        }
    }
    cout << "Ticket ID not found.\n";
    return false;
}

bool saveRecords() {
    ofstream fout("AirlineData.txt"); // New filename
    if (!fout) {
        cerr << "Error opening file for writing!" << endl;
        return false;
    }

    fout << ticketCount << ' ' << nextId << '\n';

    for (int i = 0; i < ticketCount; ++i) {
        fout << tickets[i].id << ' '
             << tickets[i].passengerName << '|' // Use pipe separator for names with spaces
             << tickets[i].destination << '|'
             << tickets[i].flightNo << '|'
             << tickets[i].status << '\n';
    }

    fout.close();
    return true;
}

bool loadRecords() {
    ifstream fin("AirlineData.txt"); // New filename
    if (!fin) {
        cerr << "Error opening file for reading!" << endl;
        return false;
    }

    fin >> ticketCount >> nextId;
    fin.ignore();

    for (int i = 0; i < ticketCount; ++i) {
        fin >> tickets[i].id;
        fin >> ws; // consume whitespace

        // Use getline with delimiters to handle spaces in names
        fin.getline(tickets[i].passengerName, 50, '|');
        fin.getline(tickets[i].destination, 50, '|');
        fin.getline(tickets[i].flightNo, 50, '|');
        fin.getline(tickets[i].status, 20);
    }

    fin.close();
    return true;
}

// Search tickets
void searchTickets() {
    if (ticketCount == 0) {
        setColor(COLOR_WARNING);  // Yellow warning
        cout << "\n=====================\n";
        cout << " System is empty!    \n";
        cout << "=====================\n";
        setColor(COLOR_DEFAULT);
        return;
    }

    char searchTerm[50];
    setColor(COLOR_SUCCESS);  // Green prompt
    cout << "\nEnter Passenger Name or Destination to search: ";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.getline(searchTerm, 50);

    std::string searchStr = searchTerm;

    setColor(COLOR_INFO);
    cout << "\n================ SEARCH RESULTS ================\n";
    cout << left << setw(8) << "Tkt ID" << setw(22) << "Passenger Name"
         << setw(20) << "Destination" << setw(15) << "Flight No."
         << setw(12) << "Status" << endl;
    cout << "------------------------------------------------------------------------------\n";
    setColor(COLOR_DEFAULT);
    bool found = false;

    for (int i = 0; i < ticketCount; i++) {
        std::string nameStr(tickets[i].passengerName);
        std::string destStr(tickets[i].destination);
        
        // Search logic
        if (nameStr.find(searchStr) != std::string::npos || 
            destStr.find(searchStr) != std::string::npos) {
            
            found = true;
            if (strcmp(tickets[i].status, "Cancelled") == 0)
                setColor(COLOR_DARK_GRAY); 
            else
                setColor(COLOR_SUCCESS); 
            
            cout << left << setw(8) << tickets[i].id
                 << setw(22) << tickets[i].passengerName
                 << setw(20) << tickets[i].destination
                 << setw(15) << tickets[i].flightNo
                 << setw(12) << tickets[i].status << endl;
        }
    }

    if (!found) {
        setColor(COLOR_WARNING);  // Yellow warning
        cout << "No tickets found matching criteria.\n";
    }
    setColor(COLOR_DEFAULT);
    cout << "------------------------------------------------------------------------------\n";
}

// Display a message below the menu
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

// Clear console screen and show menu
void clearAndShowMenu() {
    clearScreen();
    showBanner();
}

int main() {
    int choice;
    bool success;
    int newId;
    clearScreen();
    showBanner();

    while (true) {
        showMenu();
        while (!(cin >> choice)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            setColor(COLOR_ERROR); // Red color for error
            cout << "Invalid input. Please enter a number between 1 and 8: ";
            setColor(COLOR_DEFAULT);
        }
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        clearAndShowMenu(); // clear screen and show banner/menu again
        
        switch (choice) {
            case 1: // Book Ticket
                newId = bookTicket();
                if (newId > 0) {
                    displayMessage("Ticket booked successfully!");
                } else {
                    displayMessage("Failed: System full");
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

                displayTickets();  // Show all tickets first
                success = cancelTicket();  // Then ask for ID
                if (success)
                    displayMessage("Ticket marked as CANCELLED.");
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
                clearAndShowMenu();
                success = loadRecords();
                if (success) {
                    displayMessage("Records loaded successfully.");
                    displayTickets();  // Show the loaded data
                } else {
                    displayMessage("Error: Could not load data (File missing).");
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
                setColor(COLOR_ERROR); // red
                cout << "Invalid choice. Please select between 1 and 8.\n";
                setColor(COLOR_DEFAULT);
                break;
        }
    }

    return 0;
}