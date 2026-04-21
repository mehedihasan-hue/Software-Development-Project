#include <iostream>
#include <string>
#include <vector>
#include <iomanip>
#include <fstream>
using namespace std;

// ===== ROOM CLASS =====
class Room {
public:
    int roomNumber;
    string type;
    double price;
    bool isBooked;

    Room(int num, string t, double p) {
        roomNumber = num;
        type = t;
        price = p;
        isBooked = false;
    }
};

// ===== BOOKING CLASS =====
class Booking {
public:
    string guestName;
    string phoneNumber;
    string nidNumber;
    string address;
    int roomNumber;
    int days;
    double totalBill;
    bool checkedIn;

    Booking() {} // default constructor

    Booking(string name, string phone, string nid, string addr, int rNum, int d, double bill)
        : guestName(name), phoneNumber(phone), nidNumber(nid), address(addr),
          roomNumber(rNum), days(d), totalBill(bill), checkedIn(false) {}

    // save booking to file
    void saveBookingToFile() {
        ofstream out("bookings.txt", ios::app);
        if (out.is_open()) {
            out << guestName << "," << phoneNumber << "," << nidNumber << "," << address
                << "," << roomNumber << "," << days << "," << totalBill << "," << checkedIn << "\n";
            out.close();
        }
    }
};

// ===== HOTEL CLASS =====
class Hotel {
    vector<Room> rooms;
    vector<Booking> bookings;

public:
    Hotel() {
        rooms.push_back(Room(101, "Single", 1500));
        rooms.push_back(Room(102, "Double", 2500));
        rooms.push_back(Room(103, "Deluxe", 4000));
        loadBookingsFromFile();
    }

    // Load existing bookings from file
    void loadBookingsFromFile() {
        ifstream in("bookings.txt");
        if (!in.is_open()) return;

        string line;
        while (getline(in, line)) {
            Booking b;
            size_t pos = 0;
            string token;
            vector<string> tokens;
            while ((pos = line.find(',')) != string::npos) {
                token = line.substr(0, pos);
                tokens.push_back(token);
                line.erase(0, pos + 1);
            }
            tokens.push_back(line); // last value

            if (tokens.size() == 8) {
                b.guestName = tokens[0];
                b.phoneNumber = tokens[1];
                b.nidNumber = tokens[2];
                b.address = tokens[3];
                b.roomNumber = stoi(tokens[4]);
                b.days = stoi(tokens[5]);
                b.totalBill = stod(tokens[6]);
                b.checkedIn = (tokens[7] == "1" || tokens[7] == "true");

                bookings.push_back(b);

                // Mark room as booked
                for (auto &r : rooms)
                    if (r.roomNumber == b.roomNumber)
                        r.isBooked = true;
            }
        }
        in.close();
    }

    void showAvailableRooms() {
        cout << "\n--- Available Rooms ---\n";
        for (auto &r : rooms) {
            if (!r.isBooked)
                cout << "Room " << r.roomNumber << " | Type: " << r.type
                     << " | Price per day: " << r.price << " BDT\n";
        }
    }

    void bookRoom() {
        string name, phone, nid, address;
        int days, roomNo;
        showAvailableRooms();
        cout << "\nEnter guest name: ";
        cin.ignore();
        getline(cin, name);
        cout << "Enter phone number: ";
        getline(cin, phone);
        cout << "Enter NID card number: ";
        getline(cin, nid);
        cout << "Enter home address: ";
        getline(cin, address);
        cout << "Enter room number to book: ";
        cin >> roomNo;
        cout << "Enter number of days: ";
        cin >> days;

        for (auto &r : rooms) {
            if (r.roomNumber == roomNo && !r.isBooked) {
                double total = r.price * days;
                Booking b(name, phone, nid, address, roomNo, days, total);
                bookings.push_back(b);
                b.saveBookingToFile(); // save to file
                r.isBooked = true;
                cout << "\n Booking successful! Total Bill: " << total << " BDT\n";

                // save booking history
                ofstream hist("checkin_history.txt", ios::app);
                if (hist.is_open()) {
                    hist << name << "," << roomNo << "," << "Booked" << "\n";
                    hist.close();
                }
                return;
            }
        }
        cout << " Room not available or invalid room number.\n";
    }

    void checkIn() {
        string name;
        cout << "\nEnter guest name to check-in: ";
        cin.ignore();
        getline(cin, name);

        for (auto &b : bookings) {
            if (b.guestName == name && !b.checkedIn) {
                b.checkedIn = true;
                cout << "✅ Check-in successful for " << name << " (Room " << b.roomNumber << ").\n";

                // Update bookings file
                updateBookingsFile();

                // save check-in history
                ofstream hist("checkin_history.txt", ios::app);
                if (hist.is_open()) {
                    hist << name << "," << b.roomNumber << "," << "CheckIn" << "\n";
                    hist.close();
                }
                return;
            }
        }
        cout << "❌ No booking found for this guest.\n";
    }

    void checkOut() {
        string name;
        cout << "\nEnter guest name to check-out: ";
        cin.ignore();
        getline(cin, name);

        for (size_t i = 0; i < bookings.size(); ++i) {
            if (bookings[i].guestName == name && bookings[i].checkedIn) {
                cout << "\n--- Bill Details ---\n";
                cout << "Guest Name : " << bookings[i].guestName << endl;
                cout << "Phone No   : " << bookings[i].phoneNumber << endl;
                cout << "NID Number : " << bookings[i].nidNumber << endl;
                cout << "Address    : " << bookings[i].address << endl;
                cout << "Room No    : " << bookings[i].roomNumber << endl;
                cout << "Days Stayed: " << bookings[i].days << endl;
                cout << "Total Bill : " << bookings[i].totalBill << " BDT\n";

                for (auto &r : rooms) {
                    if (r.roomNumber == bookings[i].roomNumber) {
                        r.isBooked = false;
                        break;
                    }
                }

                // save checkout history
                ofstream hist("checkout_history.txt", ios::app);
                if (hist.is_open()) {
                    hist << name << "," << bookings[i].roomNumber << "," << "CheckOut" << "\n";
                    hist.close();
                }

                bookings.erase(bookings.begin() + i);
                updateBookingsFile(); // update bookings.txt

                cout << "\n Check-out completed successfully!\n";
                return;
            }
        }
        cout << " No checked-in guest found with that name.\n";
    }

    void updateBookingsFile() {
        ofstream out("bookings.txt", ios::trunc);
        for (auto &b : bookings) {
            out << b.guestName << "," << b.phoneNumber << "," << b.nidNumber << "," << b.address
                << "," << b.roomNumber << "," << b.days << "," << b.totalBill << "," << b.checkedIn << "\n";
        }
        out.close();
    }

    void showAllBookings() {
        cout << "\n--- Current Bookings ---\n";
        if (bookings.empty()) {
            cout << "No current bookings.\n";
            return;
        }
        for (auto &b : bookings) {
            cout << left << setw(15) << b.guestName
                 << " | Phone: " << b.phoneNumber
                 << " | NID: " << b.nidNumber
                 << " | Room: " << b.roomNumber
                 << " | Days: " << b.days
                 << " | Bill: " << b.totalBill
                 << " | Checked-in: " << (b.checkedIn ? "Yes" : "No") << endl;
        }
    }

    void searchBooking() {
        int choice;
        cout << "\nSearch Booking By:\n1. Phone Number\n2. NID Number\nEnter choice: ";
        cin >> choice;
        cin.ignore();

        string input;
        if (choice == 1) {
            cout << "Enter phone number: ";
            getline(cin, input);
        } else if (choice == 2) {
            cout << "Enter NID number: ";
            getline(cin, input);
        } else {
            cout << "Invalid choice!\n";
            return;
        }

        for (auto &b : bookings) {
            if ((choice == 1 && b.phoneNumber == input) || (choice == 2 && b.nidNumber == input)) {
                cout << "\n--- Booking Found ---\n";
                cout << "Guest Name : " << b.guestName << endl;
                cout << "Phone No   : " << b.phoneNumber << endl;
                cout << "NID Number : " << b.nidNumber << endl;
                cout << "Address    : " << b.address << endl;
                cout << "Room No    : " << b.roomNumber << endl;
                cout << "Days Stayed: " << b.days << endl;
                cout << "Total Bill : " << b.totalBill << " BDT\n";
                cout << "Checked-in : " << (b.checkedIn ? "Yes" : "No") << endl;
                return;
            }
        }
        cout << "❌ No booking found for given information.\n";
    }

    void showGraph() {
        int booked = 0, available = 0;
        for (auto &r : rooms) {
            if (r.isBooked) booked++;
            else available++;
        }

        cout << "\n===== ROOM BOOKING GRAPH =====\n";
        cout << "Booked Rooms   : ";
        for (int i = 0; i < booked; ++i) cout << "#";
        cout << " (" << booked << ")\n";

        cout << "Available Rooms: ";
        for (int i = 0; i < available; ++i) cout << "#";
        cout << " (" << available << ")\n";
        cout << "==============================\n";
    }

    void addRoom() {
        int num;
        string type;
        double price;
        cout << "\nEnter new room number: ";
        cin >> num;
        cout << "Enter room type: ";
        cin >> type;
        cout << "Enter price per day: ";
        cin >> price;
        rooms.push_back(Room(num, type, price));
        cout << "✅ Room added successfully!\n";
    }
};

// ===== LOGIN SYSTEM =====
bool login(string &role) {
    string user, pass;
    cout << "\n=== HOTEL LOGIN ===\nEnter username: ";
    cin >> user;
    cout << "Enter password: ";
    cin >> pass;

    if (user == "admin" && pass == "1234") role = "Admin";
    else if (user == "reception" && pass == "2222") role = "Receptionist";
    else if (user == "staff" && pass == "3333") role = "Staff";
    else {
        cout << "❌ Invalid credentials!\n";
        return false;
    }
    return true;
}

// ===== MAIN =====
int main() {
    Hotel hotel;
    string role;
    if (!login(role)) return 0;

    int choice;
    do {
        cout << "\n===== " << role << " DASHBOARD =====\n";
        if (role == "Admin") {
            cout << "1. View Available Rooms\n2. Add Room\n3. View All Bookings\n4. Search Booking\n5. Show Booking Graph\n6. Logout\nEnter choice: ";
            cin >> choice;
            switch (choice) {
                case 1: hotel.showAvailableRooms(); break;
                case 2: hotel.addRoom(); break;
                case 3: hotel.showAllBookings(); break;
                case 4: hotel.searchBooking(); break;
                case 5: hotel.showGraph(); break;
                case 6: cout << "Logging out...\n"; main(); break;
                default: cout << "Invalid choice!\n";
            }
        } else if (role == "Receptionist") {
            cout << "1. Book Room\n2. Check-In Guest\n3. Check-Out Guest\n4. View All Bookings\n5. Search Booking\n6. Show Booking Graph\n7. Logout\nEnter choice: ";
            cin >> choice;
            switch (choice) {
                case 1: hotel.bookRoom(); break;
                case 2: hotel.checkIn(); break;
                case 3: hotel.checkOut(); break;
                case 4: hotel.showAllBookings(); break;
                case 5: hotel.searchBooking(); break;
                case 6: hotel.showGraph(); break;
                case 7: cout << "Logging out...\n"; main(); break;
                default: cout << "Invalid choice!\n";
            }
        } else if (role == "Staff") {
            cout << "1. View All Bookings\n2. Search Booking\n3. Show Booking Graph\n4. Logout\nEnter choice: ";
            cin >> choice;
            switch (choice) {
                case 1: hotel.showAllBookings(); break;
                case 2: hotel.searchBooking(); break;
                case 3: hotel.showGraph(); break;
                case 4: cout << "Logging out...\n"; main(); break;
                default: cout << "Invalid choice!\n";
            }
        }
    } while ((role == "Admin" && choice != 6) ||
             (role == "Receptionist" && choice != 7) ||
             (role == "Staff" && choice != 4));

    cout << "\nThank you for using the Hotel Management System!\n";
    return 0;
}
