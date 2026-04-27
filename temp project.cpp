#include <iostream>
#include <string>
using namespace std;

const int MAX = 50;

// ================= USER =================
class User {
protected:
    int id;
    string name;
public:
    User() {}
    User(int id, string name) {
        this->id = id;
        this->name = name;
    }
    virtual void display() = 0;
};

// ================= PASSENGER =================
class Passenger : public User {
private:
    int routeID;
public:
    Passenger() {}
    Passenger(int id, string name, int routeID)
        : User(id, name) {
        this->routeID = routeID;
    }

    void display() {
        cout << "Passenger ID: " << id
             << ", Name: " << name
             << ", Route ID: " << routeID << endl;
    }
};

// ================= DRIVER =================
class Driver {
private:
    int driverID;
    string name;
public:
    Driver() {}
    Driver(int id, string name) {
        driverID = id;
        this->name = name;
    }

    int getID() { return driverID; }

    void display() {
        cout << "Driver ID: " << driverID
             << ", Name: " << name << endl;
    }
};

// ================= BUS =================
class Bus {
private:
    int busID;
    int capacity;
    string plate;
    int driverID; // store driver ID
public:
    Bus() { driverID = -1; }

    Bus(int id, int cap, string plate) {
        busID = id;
        capacity = cap;
        this->plate = plate;
        driverID = -1;
    }

    int getID() { return busID; }

    void assignDriver(int dID) {
        driverID = dID;
    }

    void display() {
        cout << "Bus ID: " << busID
             << ", Plate: " << plate
             << ", Capacity: " << capacity;

        if (driverID != -1)
            cout << ", Driver ID: " << driverID;
        else
            cout << ", No Driver Assigned";

        cout << endl;
    }
};

// ================= STOP =================
class Stop {
private:
    string name;
public:
    Stop() {}
    Stop(string name) {
        this->name = name;
    }

    void display() {
        cout << name << " ";
    }
};

// ================= ROUTE =================
class Route {
private:
    int routeID;
    Stop stops[10];
    int stopCount;
public:
    Route() { stopCount = 0; }

    Route(int id) {
        routeID = id;
        stopCount = 0;
    }

    int getID() { return routeID; }

    void addStop(string name) {
        if (stopCount < 10) {
            stops[stopCount++] = Stop(name);
        }
    }

    void display() {
        cout << "Route ID: " << routeID << " | Stops: ";
        for (int i = 0; i < stopCount; i++)
            stops[i].display();
        cout << endl;
    }
};

// ================= SYSTEM =================
class TransportSystem {
private:
    Bus buses[MAX];
    Driver drivers[MAX];
    Route routes[MAX];
    Passenger passengers[MAX];

    int busCount, driverCount, routeCount, passengerCount;

public:
    TransportSystem() {
        busCount = driverCount = routeCount = passengerCount = 0;
    }

    // ---------- SEARCH HELPERS ----------
    int findBus(int id) {
        for (int i = 0; i < busCount; i++)
            if (buses[i].getID() == id)
                return i;
        return -1;
    }

    int findDriver(int id) {
        for (int i = 0; i < driverCount; i++)
            if (drivers[i].getID() == id)
                return i;
        return -1;
    }

    // ---------- ADD ----------
    void addBus() {
        int id, cap;
        string plate;

        cout << "Enter Bus ID: "; cin >> id;
        cout << "Enter Capacity: "; cin >> cap;
        cout << "Enter Plate: "; cin >> plate;

        buses[busCount++] = Bus(id, cap, plate);
    }

    void addDriver() {
        int id;
        string name;

        cout << "Enter Driver ID: "; cin >> id;
        cout << "Enter Name: "; cin >> name;

        drivers[driverCount++] = Driver(id, name);
    }

    void addRoute() {
        int id, n;
        string stop;

        cout << "Enter Route ID: "; cin >> id;
        routes[routeCount] = Route(id);

        cout << "Number of stops: ";
        cin >> n;

        for (int i = 0; i < n; i++) {
            cout << "Enter stop " << i + 1 << ": ";
            cin >> stop;
            routes[routeCount].addStop(stop);
        }

        routeCount++;
    }

    void addPassenger() {
        int id, routeID;
        string name;

        cout << "Enter Passenger ID: "; cin >> id;
        cout << "Enter Name: "; cin >> name;
        cout << "Enter Route ID: "; cin >> routeID;

        passengers[passengerCount++] = Passenger(id, name, routeID);
    }

    // ---------- ASSIGN DRIVER ----------
    void assignDriverToBus() {
        int busID, driverID;

        cout << "Enter Bus ID: ";
        cin >> busID;

        int bIndex = findBus(busID);
        if (bIndex == -1) {
            cout << "Bus not found!\n";
            return;
        }

        cout << "Enter Driver ID: ";
        cin >> driverID;

        int dIndex = findDriver(driverID);
        if (dIndex == -1) {
            cout << "Driver not found!\n";
            return;
        }

        buses[bIndex].assignDriver(driverID);
        cout << "Driver assigned successfully!\n";
    }

    // ---------- DISPLAY ----------
    void showBuses() {
        for (int i = 0; i < busCount; i++)
            buses[i].display();
    }

    void showDrivers() {
        for (int i = 0; i < driverCount; i++)
            drivers[i].display();
    }

    void showRoutes() {
        for (int i = 0; i < routeCount; i++)
            routes[i].display();
    }

    void showPassengers() {
        for (int i = 0; i < passengerCount; i++)
            passengers[i].display();
    }
};

// ================= MAIN =================
int main() {
    TransportSystem system;
    int choice;

    do {
        cout << "\n===== TRANSPORT MANAGEMENT SYSTEM =====\n";
        cout << "1. Add Bus\n";
        cout << "2. Add Driver\n";
        cout << "3. Add Route\n";
        cout << "4. Add Passenger\n";
        cout << "5. Assign Driver to Bus\n";
        cout << "6. Show Buses\n";
        cout << "7. Show Drivers\n";
        cout << "8. Show Routes\n";
        cout << "9. Show Passengers\n";
        cout << "0. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {
            case 1: system.addBus(); break;
            case 2: system.addDriver(); break;
            case 3: system.addRoute(); break;
            case 4: system.addPassenger(); break;
            case 5: system.assignDriverToBus(); break;
            case 6: system.showBuses(); break;
            case 7: system.showDrivers(); break;
            case 8: system.showRoutes(); break;
            case 9: system.showPassengers(); break;
        }

    } while (choice != 0);

    return 0;
}