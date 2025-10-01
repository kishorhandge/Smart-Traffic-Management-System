#include <iostream>
#include <string>
using namespace std;

#define MAX_LANES 5
#define MAX_VEHICLES 50
#define MAX_HISTORY 100

//////////////////////////
// Vehicle Class
//////////////////////////
class Vehicle {
private:
    string vehicleNumber;
    string type;      // Car, Bike, Bus
    string ownerName;
    int entryTime;    // Simulated as integer
public:
    Vehicle() {
        vehicleNumber = "";
        type = "";
        ownerName = "";
        entryTime = 0;
    }

    Vehicle(string num, string t, string owner, int time) {
        vehicleNumber = num;
        type = t;
        ownerName = owner;
        entryTime = time;
    }

    string getType() { return type; }
    string getNumber() { return vehicleNumber; }
    string getOwner() { return ownerName; }
    int getEntryTime() { return entryTime; }

    void display() {
        cout << "Vehicle Number: " << vehicleNumber
             << " | Type: " << type
             << " | Owner: " << ownerName
             << " | Entry Time: " << entryTime << endl;
    }
};

//////////////////////////
// TrafficSignal Class
//////////////////////////
class TrafficSignal {
private:
    string color;    // Red, Green, Yellow
    int duration;    // seconds
    int timer;       // counts down
public:
    TrafficSignal() {
        color = "Red";
        duration = 5;
        timer = duration;
    }

    TrafficSignal(string c, int d) {
        color = c;
        duration = d;
        timer = duration;
    }

    void setColor(string c) { color = c; }
    string getColor() { return color; }

    void setDuration(int d) { duration = d; timer = d; }
    int getDuration() { return duration; }

    void autoCycle() {
        // simple simulation: countdown timer, switch color
        timer--;
        if (timer <= 0) {
            if (color == "Red") color = "Green";
            else if (color == "Green") color = "Yellow";
            else color = "Red";

            timer = duration;
        }
    }

    void displaySignal() {
        cout << "Signal: " << color << " | Time left: " << timer << " sec\n";
    }
};

//////////////////////////
// Lane Class
//////////////////////////
class Lane {
private:
    string laneName;
    Vehicle* vehicles[MAX_VEHICLES];        // waiting vehicles
    Vehicle* passedVehicles[MAX_HISTORY];   // passed vehicles
    int vehicleCount;
    int passedCount;

    // Vehicle statistics
    int carCount, bikeCount, busCount;

    TrafficSignal signal;

public:
    Lane() {
        laneName = "Unnamed";
        vehicleCount = 0;
        passedCount = 0;
        carCount = bikeCount = busCount = 0;
    }

    Lane(string name, TrafficSignal s) {
        laneName = name;
        signal = s;
        vehicleCount = 0;
        passedCount = 0;
        carCount = bikeCount = busCount = 0;
    }

    ~Lane() {
        for (int i = 0; i < vehicleCount; i++) delete vehicles[i];
        for (int i = 0; i < passedCount; i++) delete passedVehicles[i];
    }

    string getName() { return laneName; }

    void addVehicle(Vehicle* v) {
        if (vehicleCount < MAX_VEHICLES) {
            vehicles[vehicleCount++] = v;
            string t = v->getType();
            if (t == "Car" || t == "car") carCount++;
            else if (t == "Bike" || t == "bike") bikeCount++;
            else if (t == "Bus" || t == "bus") busCount++;

            cout << "Vehicle " << v->getNumber() << " added to lane " << laneName << endl;
        } else {
            cout << "Lane full! Vehicle waiting...\n";
        }
    }

    void passVehicle() {
        if (vehicleCount <= 0) return;

        Vehicle* v = vehicles[0];

        // Move all remaining vehicles forward
        for (int i = 1; i < vehicleCount; i++) vehicles[i-1] = vehicles[i];
        vehicleCount--;

        if (passedCount < MAX_HISTORY) passedVehicles[passedCount++] = v;
    }

    void displayVehicles() {
        cout << "\nVehicles waiting in lane " << laneName << ":\n";
        for (int i = 0; i < vehicleCount; i++) vehicles[i]->display();
    }

    void displayPassedVehicles() {
        cout << "\n--- Vehicles Passed in lane " << laneName << " ---\n";
        for (int i = 0; i < passedCount; i++) passedVehicles[i]->display();
    }

    void displayStats() {
        cout << "Lane Stats | Cars: " << carCount
             << " | Bikes: " << bikeCount
             << " | Buses: " << busCount
             << " | Waiting: " << vehicleCount
             << " | Passed: " << passedCount << endl;
    }

    void displaySignal() {
        signal.displaySignal();
    }

    void changeSignal(string newColor, int newDuration) {
        signal.setColor(newColor);
        signal.setDuration(newDuration);
        cout << "Signal updated for lane " << laneName << endl;
    }

    void simulateCycle() {
        signal.autoCycle();
        if (signal.getColor() == "Green") passVehicle();
    }
};

//////////////////////////
// TrafficManagement Class
//////////////////////////
class TrafficManagement {
private:
    Lane* lanes[MAX_LANES];
    int laneCount;
    int currentTime;
public:
    TrafficManagement() {
        laneCount = 0;
        currentTime = 0;
    }

    ~TrafficManagement() {
        for (int i = 0; i < laneCount; i++) delete lanes[i];
    }

    void addLane() {
        if (laneCount >= MAX_LANES) {
            cout << "Maximum lanes reached!\n";
            return;
        }
        string name, color;
        int duration;
        cout << "Enter lane name: ";
        cin >> name;
        cout << "Enter signal color: ";
        cin >> color;
        cout << "Enter signal duration (sec): ";
        cin >> duration;
        TrafficSignal ts(color, duration);
        lanes[laneCount++] = new Lane(name, ts);
        cout << "Lane " << name << " added.\n";
    }

    void addVehicleToLane() {
        if (laneCount == 0) {
            cout << "No lanes available. Add lane first!\n";
            return;
        }

        int laneIndex;
        cout << "Select lane (0 to " << laneCount-1 << "): ";
        cin >> laneIndex;
        if (laneIndex < 0 || laneIndex >= laneCount) {
            cout << "Invalid lane!\n";
            return;
        }

        string num, type, owner;
        cout << "Enter vehicle number: ";
        cin >> num;
        cout << "Enter vehicle type (Car/Bike/Bus): ";
        cin >> type;
        cout << "Enter owner name: ";
        cin >> owner;

        Vehicle* v = new Vehicle(num, type, owner, currentTime);
        lanes[laneIndex]->addVehicle(v);
    }

    void changeLaneSignal() {
        if (laneCount == 0) {
            cout << "No lanes available.\n";
            return;
        }

        int laneIndex;
        cout << "Select lane (0 to " << laneCount-1 << "): ";
        cin >> laneIndex;
        if (laneIndex < 0 || laneIndex >= laneCount) {
            cout << "Invalid lane!\n";
            return;
        }

        string color;
        int duration;
        cout << "Enter new signal color: ";
        cin >> color;
        cout << "Enter new signal duration: ";
        cin >> duration;
        lanes[laneIndex]->changeSignal(color, duration);
    }

    void displayAllLanes() {
        if (laneCount == 0) {
            cout << "No lanes available.\n";
            return;
        }
        for (int i = 0; i < laneCount; i++) {
            cout << "\nLane " << i << ": " << lanes[i]->getName() << endl;
            lanes[i]->displaySignal();
            lanes[i]->displayVehicles();
            lanes[i]->displayStats();
        }
    }

    void displayLaneHistory() {
        if (laneCount == 0) {
            cout << "No lanes available.\n";
            return;
        }
        for (int i = 0; i < laneCount; i++) {
            lanes[i]->displayPassedVehicles();
        }
    }

    void simulateTrafficCycle() {
        currentTime++;
        cout << "\n--- Traffic Simulation Cycle: " << currentTime << " ---\n";
        for (int i = 0; i < laneCount; i++) {
            lanes[i]->simulateCycle();
        }
    }

    void run() {
        int choice;
        do {
            cout << "\n===== SMART TRAFFIC MANAGEMENT SYSTEM =====\n";
            cout << "1. Add Lane\n";
            cout << "2. Add Vehicle to Lane\n";
            cout << "3. Change Lane Signal\n";
            cout << "4. Display All Lanes & Stats\n";
            cout << "5. Display Vehicle History\n";
            cout << "6. Simulate Traffic Cycle\n";
            cout << "7. Exit\n";
            cout << "Enter choice: ";
            cin >> choice;

            switch(choice) {
                case 1: addLane(); break;
                case 2: addVehicleToLane(); break;
                case 3: changeLaneSignal(); break;
                case 4: displayAllLanes(); break;
                case 5: displayLaneHistory(); break;
                case 6: simulateTrafficCycle(); break;
                case 7: cout << "Exiting system.\n"; break;
                default: cout << "Invalid choice!\n";
            }
        } while(choice != 7);
    }
};

//////////////////////////
// MAIN FUNCTION
//////////////////////////
int main() {
    TrafficManagement system;
    system.run();
    return 0;
}
