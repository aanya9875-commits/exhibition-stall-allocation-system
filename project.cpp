#include <iostream>
#include <string>
using namespace std;

// Class for storing stall details
class Stall {
public:
    int stallNo;
    int size;
    int rent;
    bool booked;

    // Constructor
    Stall() {
        booked = false;
    }

    // Destructor
    ~Stall() {
    }
};

// Class for storing exhibitor details
class Exhibitor {
public:
    string name;
    int choice;
    int stall;

    // Constructor
    Exhibitor() {
        stall = -1;
    }

    // Destructor
    ~Exhibitor() {
    }
};

// Main exhibition class
class Exhibition {
private:
    Stall *s;
    Exhibitor *e;

    int totalStalls;
    int totalExhibitors;

public:

    // Constructor
    Exhibition(int a, int b) {
        totalStalls = a;
        totalExhibitors = b;

        // Creating arrays dynamically
        s = new Stall[totalStalls];
        e = new Exhibitor[totalExhibitors];
    }

    // Destructor
    ~Exhibition() {
        delete[] s;
        delete[] e;

        cout << "\nMemory released successfully!";
    }

    // Taking stall details
    void addStalls() {
        cout << "\n--- Enter Stall Details ---\n";

        for(int i = 0; i < totalStalls; i++) {

            cout << "\nEnter Stall Number: ";
            cin >> s[i].stallNo;

            cout << "Enter Size (1=Small, 2=Medium, 3=Large): ";
            cin >> s[i].size;

            cout << "Enter Rent: ";
            cin >> s[i].rent;
        }
    }

    // Taking exhibitor details
    void addExhibitors() {
        cout << "\n--- Enter Exhibitor Details ---\n";

        for(int i = 0; i < totalExhibitors; i++) {

            cout << "\nEnter Exhibitor Name: ";
            cin >> ws;
            getline(cin, e[i].name);

            cout << "Enter Preferred Size (1=Small, 2=Medium, 3=Large): ";
            cin >> e[i].choice;
        }
    }

    // Allotting stalls
    void allotStalls() {

        if(totalExhibitors > totalStalls) {
            throw "Not enough stalls available!";
        }

        for(int i = 0; i < totalExhibitors; i++) {

            int pos = -1;

            // Finding a suitable stall
            for(int j = 0; j < totalStalls; j++) {

                if(s[j].booked == false &&
                   s[j].size >= e[i].choice) {

                    if(pos == -1 || s[j].size < s[pos].size) {
                        pos = j;
                    }
                }
            }

            if(pos == -1) {
                throw "Required stall is not available!";
            }

            s[pos].booked = true;
            e[i].stall = pos;
        }
    }

    // Displaying final details
    void display() {

        int totalRent = 0;

        cout << "\n\n===== STALL ALLOCATION DETAILS =====\n";

        for(int i = 0; i < totalExhibitors; i++) {

            int x = e[i].stall;

            cout << "\nExhibitor Name: " << e[i].name;
            cout << "\nStall Number: " << s[x].stallNo;
            cout << "\nStall Size: " << s[x].size;
            cout << "\nRent: Rs. " << s[x].rent;

            totalRent = totalRent + s[x].rent;

            cout << "\n-----------------------------";
        }

        cout << "\n\nTotal Rent Collected: Rs. " << totalRent;

        // Showing unallotted stalls
        cout << "\n\nUnallotted Stalls:\n";

        int count = 0;

        for(int i = 0; i < totalStalls; i++) {

            if(s[i].booked == false) {
                cout << "\nStall Number: " << s[i].stallNo;
                count++;
            }
        }

        if(count == 0) {
            cout << "No unallotted stalls.";
        }
    }
};

// Main function
int main() {

    int a, b;

    cout << "===== EXHIBITION STALL ALLOCATION SYSTEM =====\n";

    cout << "\nEnter Number of Stalls: ";
    cin >> a;

    cout << "Enter Number of Exhibitors: ";
    cin >> b;

    if(a <= 0 || b <= 0) {
        cout << "Invalid Input!";
        return 0;
    }

    try {

        Exhibition obj(a, b);

        obj.addStalls();

        obj.addExhibitors();

        obj.allotStalls();

        obj.display();

    }

    catch(const char* msg) {
        cout << "\nError: " << msg;
    }

    return 0;
}