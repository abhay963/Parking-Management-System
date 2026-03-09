#include <iostream>
#include <string>
#include <algorithm>
using namespace std;

class Node {
public:
    string vehicleNumber;
    string ownerName;
    int parkingTime;
    Node* next;

    Node(string v, string o, int t) {
        vehicleNumber = v;
        ownerName = o;
        parkingTime = t;
        next = NULL;
    }
};

class ParkingSystem {
private:
    Node* head;

public:
    ParkingSystem() {
        head = NULL;
    }

    void addVehicle(string vehicleNumber, string ownerName, int parkingTime) {
        Node* newNode = new Node(vehicleNumber, ownerName, parkingTime);

        if (head == NULL) {
            head = newNode;
            cout << "Vehicle added successfully\n";
            return;
        }

        Node* temp = head;

        while (temp->next != NULL) {
            temp = temp->next;
        }

        temp->next = newNode;
        cout << "Vehicle added successfully\n";
    }

    void displayVehicles() {
        if (head == NULL) {
            cout << "Parking lot is empty\n";
            return;
        }

        Node* temp = head;

        while (temp != NULL) {
            cout << "Vehicle No: " << temp->vehicleNumber
                 << " Owner: " << temp->ownerName
                 << " Time: " << temp->parkingTime << " hrs\n";
            temp = temp->next;
        }
    }

    void searchVehicle(string vehicleNumber) {
        Node* temp = head;

        while (temp != NULL) {
            if (temp->vehicleNumber == vehicleNumber) {
                cout << "Vehicle Found\n";
                cout << "Owner: " << temp->ownerName
                     << " Parking Time: " << temp->parkingTime << " hrs\n";
                return;
            }

            temp = temp->next;
        }

        cout << "Vehicle not found\n";
    }

    void sortVehicles() {
        if (head == NULL)
            return;

        Node* i;
        Node* j;

        for (i = head; i != NULL; i = i->next) {
            for (j = i->next; j != NULL; j = j->next) {
                if (i->parkingTime > j->parkingTime) {
                    swap(i->vehicleNumber, j->vehicleNumber);
                    swap(i->ownerName, j->ownerName);
                    swap(i->parkingTime, j->parkingTime);
                }
            }
        }

        cout << "Vehicles sorted by parking time\n";
    }

    void removeVehicle(string vehicleNumber) {
        Node* temp = head;
        Node* prev = NULL;

        if (temp != NULL && temp->vehicleNumber == vehicleNumber) {
            head = temp->next;
            delete temp;
            cout << "Vehicle removed\n";
            return;
        }

        while (temp != NULL && temp->vehicleNumber != vehicleNumber) {
            prev = temp;
            temp = temp->next;
        }

        if (temp == NULL) {
            cout << "Vehicle not found\n";
            return;
        }

        prev->next = temp->next;
        delete temp;

        cout << "Vehicle removed\n";
    }
};

int main() {
    ParkingSystem system;

    int choice, time;
    string number, owner;

    while (true) {
        cout << "\n===== Parking Management System =====\n";
        cout << "1 Add Vehicle\n";
        cout << "2 Display Vehicles\n";
        cout << "3 Search Vehicle\n";
        cout << "4 Sort Vehicles\n";
        cout << "5 Remove Vehicle\n";
        cout << "6 Exit\n";

        cout << "Enter choice: ";
        cin >> choice;

        switch (choice) {

        case 1:
            cout << "Enter Vehicle Number: ";
            cin >> number;
            cout << "Enter Owner Name: ";
            cin.ignore();
            getline(cin, owner);
            cout << "Enter Parking Time (hours): ";
            cin >> time;
            system.addVehicle(number, owner, time);
            break;

        case 2:
            system.displayVehicles();
            break;

        case 3:
            cout << "Enter Vehicle Number to search: ";
            cin >> number;
            system.searchVehicle(number);
            break;

        case 4:
            system.sortVehicles();
            break;

        case 5:
            cout << "Enter Vehicle Number to remove: ";
            cin >> number;
            system.removeVehicle(number);
            break;

        case 6:
            return 0;

        default:
            cout << "Invalid choice\n";
        }
    }
}