
#include <iostream>
#include <fstream>
#include <string>
#include <iomanip>
using namespace std;

const int MAX_ROOMS = 20;
const int ROOM_PRICE = 1500;

struct Room {
    int roomNumber;
    string customerName;
    string phone;
    int days;
    bool booked;
};

Room rooms[MAX_ROOMS];

void initializeRooms() {
    for (int i = 0; i < MAX_ROOMS; i++) {
        rooms[i].roomNumber = 101 + i;
        rooms[i].booked = false;
        rooms[i].days = 0;
    }
}

void displayRooms() {
    cout << "\n========== ROOM STATUS ==========\n";

    for (int i = 0; i < MAX_ROOMS; i++) {
        cout << "Room " << rooms[i].roomNumber << " : ";

        if (rooms[i].booked)
            cout << "Booked\n";
        else
            cout << "Available\n";
    }
}

void bookRoom() {
    int roomNumber;

    cout << "\nEnter room number (101-120): ";
    cin >> roomNumber;

    int index = roomNumber - 101;

    if (index < 0 || index >= MAX_ROOMS) {
        cout << "Invalid room number!\n";
        return;
    }

    if (rooms[index].booked) {
        cout << "Room is already booked!\n";
        return;
    }

    cin.ignore();

    cout << "Enter customer name: ";
    getline(cin, rooms[index].customerName);

    cout << "Enter phone number: ";
    getline(cin, rooms[index].phone);

    cout << "Enter number of days: ";
    cin >> rooms[index].days;

    if (rooms[index].days <= 0) {
        cout << "Invalid number of days!\n";
        rooms[index].customerName = "";
        rooms[index].phone = "";
        rooms[index].days = 0;
        return;
    }

    rooms[index].booked = true;

    cout << "\nRoom booked successfully!\n";
    cout << "Room Number: " << roomNumber << endl;
    cout << "Total Amount: Rs. "
         << rooms[index].days * ROOM_PRICE << endl;
}

void viewBookings() {
    cout << "\n========== BOOKING DETAILS ==========\n";

    bool found = false;

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].booked) {
            found = true;

            cout << "\nRoom Number: " << rooms[i].roomNumber;
            cout << "\nCustomer Name: " << rooms[i].customerName;
            cout << "\nPhone Number: " << rooms[i].phone;
            cout << "\nDays: " << rooms[i].days;
            cout << "\nTotal Bill: Rs. "
                 << rooms[i].days * ROOM_PRICE << endl;
        }
    }

    if (!found)
        cout << "No bookings available.\n";
}

void checkOut() {
    int roomNumber;

    cout << "\nEnter room number for checkout: ";
    cin >> roomNumber;

    int index = roomNumber - 101;

    if (index < 0 || index >= MAX_ROOMS ||
        !rooms[index].booked) {
        cout << "Invalid room or room is not booked!\n";
        return;
    }

    cout << "\nCustomer: " << rooms[index].customerName;
    cout << "\nTotal Bill: Rs. "
         << rooms[index].days * ROOM_PRICE << endl;

    rooms[index].booked = false;
    rooms[index].customerName = "";
    rooms[index].phone = "";
    rooms[index].days = 0;

    cout << "Checkout completed successfully!\n";
}

void cancelBooking() {
    int roomNumber;

    cout << "\nEnter room number to cancel booking: ";
    cin >> roomNumber;

    int index = roomNumber - 101;

    if (index < 0 || index >= MAX_ROOMS ||
        !rooms[index].booked) {
        cout << "No booking found for this room!\n";
        return;
    }

    rooms[index].booked = false;
    rooms[index].customerName = "";
    rooms[index].phone = "";
    rooms[index].days = 0;

    cout << "Booking cancelled successfully!\n";
}

void saveBookings() {
    ofstream file("hotel_records.txt");

    if (!file) {
        cout << "Unable to save records!\n";
        return;
    }

    for (int i = 0; i < MAX_ROOMS; i++) {
        if (rooms[i].booked) {
            file << rooms[i].roomNumber << "|"
                 << rooms[i].customerName << "|"
                 << rooms[i].phone << "|"
                 << rooms[i].days << "\n";
        }
    }

    file.close();
}

void loadBookings() {
    ifstream file("hotel_records.txt");

    if (!file)
        return;

    string line;

    while (getline(file, line)) {
        size_t p1 = line.find('|');
        size_t p2 = line.find('|', p1 + 1);
        size_t p3 = line.find('|', p2 + 1);

        if (p1 == string::npos ||
            p2 == string::npos ||
            p3 == string::npos)
            continue;

        try {
            int roomNumber = stoi(line.substr(0, p1));
            int days = stoi(line.substr(p3 + 1));
            int index = roomNumber - 101;

            if (index < 0 || index >= MAX_ROOMS ||
                days <= 0)
                continue;

            rooms[index].roomNumber = roomNumber;
            rooms[index].customerName =
                line.substr(p1 + 1, p2 - p1 - 1);
            rooms[index].phone =
                line.substr(p2 + 1, p3 - p2 - 1);
            rooms[index].days = days;
            rooms[index].booked = true;

        } catch (...) {
            continue;
        }
    }

    file.close();
}

int main() {
    initializeRooms();
    loadBookings();

    int choice;

    do {
        cout << "\n====================================\n";
        cout << "       HOTEL MANAGEMENT SYSTEM\n";
        cout << "====================================\n";
        cout << "1. Display Available Rooms\n";
        cout << "2. Book a Room\n";
        cout << "3. View Booking Details\n";
        cout << "4. Check Out\n";
        cout << "5. Cancel Booking\n";
        cout << "6. Exit\n";
        cout << "====================================\n";

        cout << "Enter your choice: ";

        if (!(cin >> choice)) {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Please enter a valid number!\n";
            continue;
        }

        switch (choice) {
            case 1:
                displayRooms();
                break;

            case 2:
                bookRoom();
                saveBookings();
                break;

            case 3:
                viewBookings();
                break;

            case 4:
                checkOut();
                saveBookings();
                break;

            case 5:
                cancelBooking();
                saveBookings();
                break;

            case 6:
                saveBookings();
                cout << "Thank you for using Hotel Management System!\n";
                break;

            default:
                cout << "Invalid choice! Try again.\n";
        }

    } while (choice != 6);

    return 0;
}
