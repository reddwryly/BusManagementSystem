#include <iostream>
#include <string>
#include <limits>
using namespace std;

struct BusStop {
    string street1; //data1
    string street2; //data2
    BusStop* next;

    //constructor
    BusStop(string s1, string s2) {
        street1 = s1;  //data1
        street2 = s2; //data2
        next = NULL;
    }
};

//Linked List
class Route {
public:
    BusStop* busStation; //head or begining of every route
    int RouteID;

    Route() {
        busStation = new BusStop("Main St.", "15th St.");
    }

    //constructor
    Route(int ID) {
        busStation = new BusStop("Main St.", "15th St."); //the bus station is a constant
        RouteID = ID;
    }

    //returns true if given stop is in the route
    bool searchStop(string s1, string s2) {
        BusStop* temp = busStation;
        while(temp != NULL) {
            if (temp->street1 == s1 && temp->street2 == s2)
                return true;
            temp = temp->next;
        }
        return false;
    }

    //adds (appends) a bus stop to the end of the route
    void addStopLast(string s1, string s2) {
        BusStop* temp = busStation;
        while(temp->next != NULL) {
            if ((temp->next->street1 == s1 && temp->next->street2 == s2) || (temp->next->street1 == s2 && temp->next->street2 == s1)) {
                cout << "Stop already exists." << endl;
                return;
            }
            temp = temp->next;
        }

        BusStop* newStop = new BusStop(s1, s2);
        BusStop* temp2 = busStation;
        while(temp2->next != NULL)
            temp2 = temp2->next;
        temp2->next = newStop;
    }

    //adds or inserts a bus stop before the specified stop
    void addStopBefore(string news1, string news2, string s1, string s2) { 
        bool found = searchStop(s1, s2) || searchStop(s2, s1);
        if (!found) {
            cout << "Bus Stop not found." << endl;
            return;
        }
        if ((busStation->street1 == s1 && busStation->street2 == s2) || (busStation->street1 == s2 && busStation->street2 == s1)) {
            cout << "Unable to add a stop before the bus station." << endl;
            return;
        }
        BusStop* temp = busStation;
        while(temp->next != NULL) {
            if ((temp->next->street1 == news1 && temp->next->street2 == news2) || (temp->next->street1 == news2 && temp->next->street2 == news1)) {
                cout << "Stop already exists." << endl;
                return;
            }
            temp = temp->next;
        }
        BusStop* newStop = new BusStop(news1, news2);
        BusStop* temp2 = busStation;
        while(temp2 != NULL && ((temp2->next->street1 != s1 && temp2->next->street2 != s2) || (temp2->next->street1 != s2 && temp2->next->street2 != s1))) {
            temp2 = temp2->next;
        }
        newStop->next = temp2->next;
        temp2->next = newStop;
    }

    //prints a formatted route list
    void displayRoute() {
        BusStop* temp = busStation;
        while(temp != NULL) {
            cout << temp->street1 << " and " << temp->street2 << endl;
            temp = temp->next;
        }
    }

    //removes a stop from a route
    void removeStop(string s1, string s2) {
        if(busStation->street1 == s1 && busStation->street2 == s2) {
            cout << "Unable to delete bus station" << endl;
            return;
        }
        BusStop* delStop = busStation;
        BusStop* prevStop = NULL;
        while(delStop != NULL && (delStop->street1 != s1 || delStop->street2 != s2)){
            prevStop = delStop;
            delStop = delStop->next;
        }
        if (delStop == NULL) {
            cout << "Stop not found." << endl;
            return;
        }
        prevStop->next = delStop->next;
        delete delStop;
        cout << "Stop removed." << endl;
    }

    //returns the total stops in a route
    int totalStops() {
        BusStop* temp = busStation;
        int totalStops = 0;
        while(temp != NULL) {
            totalStops += 1;
            temp = temp->next;
        }
        return totalStops;
    }
};

struct Bus {
    Route* route;
    int busNumber; //identifier, main data
    int miles;
    int maxMilesBeforeMaintnence;
    Bus* next;
    Bus* left;
    Bus* right;

    //default constructor
    Bus() {
        busNumber = 0;
        miles = 0;
    }

    //constructor for creating a specific Bus object 
    Bus(int RouteID, int busNum, int m, int maxM) {
        route = new Route(RouteID);
        busNumber = busNum;
        miles = m;
        maxMilesBeforeMaintnence = maxM;
        next = NULL;
        left = NULL;
        right = NULL;
    }
};

//Array of Bus objects 
class Buses {
public:
    int numberOfBuses; //length
    int parkingLotCapacity; //size
    Bus* buses;

    //constructor
    Buses() {
        numberOfBuses = 0; //length
        parkingLotCapacity = 20; //size
        buses = new Bus[parkingLotCapacity];
    }

    //adds a bus to the bus list, gets a new bus
    void addBus(int routeID, int newBusNum, int newM, int newMaxM) {
        Bus newBus = Bus(routeID, newBusNum, newM, newMaxM);
        if (numberOfBuses < parkingLotCapacity){
            buses[numberOfBuses] = newBus;
            numberOfBuses += 1;
        } else {
            cout << "No space in lot to add a new bus" << endl;
        }
    }

    //returns the index of the given bus number
    int searchBus(int busNumber) {
        int index = 21; //impossible index
        for(int i=0; i<numberOfBuses; i++) {
            if (buses[i].busNumber == busNumber){
                index = i;
                break;
            }
        }
        if (index == 21) {
            cout << "Bus not found." << endl;
        }
        return index;
    }

    //removes a bus from the the bus list, gets rid of a bus
    void removeBus(int busIDToRemove) {
        int index = searchBus(busIDToRemove);
        if(index >=0 && index < parkingLotCapacity) {
            for (int i=index; i<numberOfBuses; i++) {
                buses[i] = buses[i+1];
            }
            numberOfBuses -= 1;
            cout << "Bus removed." << endl;
        }
    }

    //displays all buses
    void showAllBuses() {
        for (int i=0; i<numberOfBuses; i++) {
            cout << "ID:" << buses[i].busNumber << " RouteID:" << buses[i].route->RouteID << " Miles:" << buses[i].miles << endl;
        }
        cout << endl;
    }

    //returns weather or not a bus is in need of maintenance based on miles driven
    bool needsMaintenance(int BusNum) {
        int index = searchBus(BusNum);
        if (buses[index].miles >= buses[index].maxMilesBeforeMaintnence)
            return true;
        return false;
    }

    //returns the total number of buses, the length
    int totalBuses() {
        return numberOfBuses;
    }
};

//Array of Route objects 
class Routes {
public:
    int numberOfRoutes; //length
    int size; //size
    Route* routes;

    //constructor
    Routes(int s) {
        numberOfRoutes = 0; //length
        size = s; //size
        routes = new Route[size];
    }

    //adds a Route to the Route list
    void addRoute(int routeID) {
        Route newRoute = Route(routeID);
        if (numberOfRoutes < size){
            routes[numberOfRoutes] = newRoute;
            numberOfRoutes += 1;
        } else {
            resize(size+1);
            routes[numberOfRoutes] = newRoute;
        }
    }

    //returns the index of the given Route id
    int searchRoute(int routeID) {
        int index = -1; //not found index flag
        for(int i=0; i<numberOfRoutes; i++) {
            if (routes[i].RouteID == routeID){
                index = i;
                break;
            }
        }
        if (index == -1) {
            cout << "Route not found." << endl;
        }
        return index;
    }

    //removes a route from the the route list
    void removeRoute(int routeIDToRemove) {
        int index = searchRoute(routeIDToRemove);
        if(index >=0 && index < size) {
            for (int i=index; i<numberOfRoutes; i++) {
                routes[i] = routes[i+1];
            }
            numberOfRoutes -= 1;
            cout << "Route removed." << endl;
        }
    }

    //displays all routes
    void showAllRoutes() {
        for (int i=0; i<numberOfRoutes; i++) {
            cout << "ID:" << routes[i].RouteID << " Stops:" << routes[i].totalStops() <<  endl;
        }
        cout << endl;
    }

    //resizes the routes list when more routes are needed
    void resize(int newSize) {
        if (newSize > size) {
            size = newSize;
            Route* temp = routes;
            for (int i=0; i<=numberOfRoutes; i++) {
                routes[i] = temp[i];
            }
            delete[] temp;
        }
    }

    //returns the total number of route, the length
    int totalRoutes() {
        return numberOfRoutes;
    }
};

//Queue
class awaitingMaintenance {
public:
    Bus* firstInLine; //front
    Bus* lastInLine; //rear

    //constuctor
    awaitingMaintenance() {
        firstInLine = NULL;
        lastInLine = NULL;
    }

    //adds a bus to the end of the maintness waitlist
    void addToWait(Buses& buses, int busNum) { 
        int index = buses.searchBus(busNum);
        if (index == 21)
            return;
        Bus* newBus = new Bus(buses.buses[index].route->RouteID, busNum, buses.buses[index].miles, buses.buses[index].maxMilesBeforeMaintnence);
        if (firstInLine == NULL) {
            firstInLine = newBus;
        } else {
            lastInLine->next = newBus;
        }
        lastInLine = newBus;
    }

    //displays the formatted waitlist
    void showWaitlist(){
        if (firstInLine == NULL) {
            cout << "No buses are waiting for maintenance." << endl;
        } else {
            Bus* temp = firstInLine;
            while (temp != NULL) {
                cout << "ID:" << temp->busNumber << " RouteID:" << temp->route->RouteID << " Miles:" << temp->miles << endl;
                temp = temp->next;
            }
            cout << endl;
        }
    }

    //removes the serviced bus from the waitlist (the old firstInLine)
    void removeFromWait() {
        if (firstInLine == NULL) {
            cout << "No buses are waiting for maintenance." << endl;
        } else if (firstInLine == lastInLine) {
            delete firstInLine;
            firstInLine = NULL;
            lastInLine = NULL;
        } else {
            Bus* delBus = firstInLine;
            firstInLine = firstInLine->next;
            delete delBus;
        }
    }

    //returns the bus number that is next in line for maintenance
    int getFirstInLine() {
        if (firstInLine == NULL) {
            cout << "No buses are waiting for maintenance." << endl;
            return -1; //not a valid busID
        } else {
            cout << "ID:" << firstInLine->busNumber << " RouteID:" << firstInLine->route->RouteID << " Miles:" << firstInLine->miles << endl;
            return firstInLine->busNumber;
        }
    }

    //returns the number of buses that need maintenance
    int busesWaiting() { 
        Bus* temp = firstInLine;
        int count = 0;
        while (temp != NULL) {
            count += 1;
            temp = temp->next;
        }
        return count;
    }

    bool searchWaitlist(int busNum) {
        Bus* temp = firstInLine;
        while(temp != NULL) {
            if (temp->busNumber == busNum)
                return true;
            temp = temp->next;
        }
        return false;
    }
};

//Stack
/*
stack is for a parking lot that many buses park in
the last bus parked blocks the other buses from leaving (LIFO)
*/
class busParking {
public:
    Bus* lastParked; //top

    //constructor
    busParking() {
        lastParked = NULL;
    }

    //adds a bus to the parking lot
    void parkBus(Buses& buses, int busNum) { 
        int index = buses.searchBus(busNum);
        if (index == 21) {
            return;
        } else if (searchParked(busNum)) {
            cout << "Bus already parked." << endl;
            return;
        }
        Bus* newBus = new Bus(buses.buses[index].route->RouteID, busNum, buses.buses[index].miles, buses.buses[index].maxMilesBeforeMaintnence);
        newBus->next = lastParked;
        lastParked = newBus;

        cout << "Bus Parked." << endl;
    }

    //displays a formatted list of all the buses in the lot
    void showParked() {
        if (lastParked == NULL) {
            cout << "lot is empty." << endl;
            return;
        }
        Bus* temp = lastParked;
        while(temp != NULL) {
            cout << "ID:" << temp->busNumber << " RouteID:" << temp->route->RouteID << " Miles:" << temp->miles << endl;
            temp = temp->next;
        }
        cout << endl;
    }

    //removes the last bus in from the parking lot
    void LeaveLot() {
        if (lastParked == NULL) {
            cout << "lot is empty." << endl;
            return;
        }
        Bus* delBus = lastParked;
        lastParked = lastParked->next;
        delete delBus;
    }

    //returns the bus that is able to leave next 
    int nextToLeave() {
        if (lastParked == NULL) {
            cout << "lot is empty." << endl;
            return -1; //not a valid bus number
        }
        cout << "ID:" << lastParked->busNumber << " RouteID:" << lastParked->route->RouteID << " Miles:" << lastParked->miles << endl;
        return lastParked->busNumber;
    }

    //returns the number of buses in the parking lot
    int busesInLot() {
        int count = 0;
        Bus* temp = lastParked;
        while (temp != NULL) {
            count += 1;
            temp = temp->next;
        }
        return count;
    }

    //returns the amount of spaces left in the lot
    int availableSpaces() {
        return 20 - busesInLot(); //20 is the total available space
    }

    //returns the number of buses that need to leave before the specified bus can leave the lot
    int busesAhead(Buses& buses, int busNum) { 
        int index = buses.searchBus(busNum);
        if (index == 21) {
            cout << "Bus not found." << endl;
            return -1; // not a valid bus number
        }
        int count = 0;
        Bus* temp = lastParked;
        while (temp != NULL) {
            if (temp->busNumber == busNum){
                break;
            }
            count += 1;
            temp = temp->next;
        }
        return count;
    }

    bool searchParked(int busNum) {
        Bus* temp = lastParked;
        while(temp != NULL) {
            if (temp->busNumber == busNum)
                return true;
            temp = temp->next;
        }
        return false;
    }

};

//Selection sort
/*
Sorts the bus array by miles lowest to highest
*/
void sortBusByMiles(Buses& buses) {
    int totalBus = buses.numberOfBuses;
    for (int i=0; i<totalBus; i++) {
        int minIndex = i;
        for (int j=i+1; j<totalBus; j++) {
            if (buses.buses[j].miles < buses.buses[minIndex].miles) {
                minIndex = j;
            }
        }
        Bus temp = buses.buses[i];
        buses.buses[i] = buses.buses[minIndex];
        buses.buses[minIndex] = temp;
    }
}

//Binary Search Tree
/*
keeps track of bus age by bus number (buses are numbered in order of purchase)
*/
class BusNumberBST {
public:
    Bus* root;

    //constructor
    BusNumberBST() {
        root = NULL;
    }

    //adds existing bus to tree
    Bus* insertBus(Buses& buses, Bus* r, int busNum) {
        int index = buses.searchBus(busNum);
        if (index == 21) {
            return r;
        } else if (r == NULL) {
            Bus* newBus = new Bus(buses.buses[index].route->RouteID, busNum, buses.buses[index].miles, buses.buses[index].maxMilesBeforeMaintnence);
            r = newBus;
        } else if (busNum > r->busNumber) {
            r->right = insertBus(buses, r->right, busNum);
        } else if (busNum < r->busNumber) {
            r->left = insertBus(buses, r->left, busNum);
        }
        return r;
    }

    //usable function to add existing bus to tree
    void AddBusToBST(Buses& buses, int busNum) {
        root = insertBus(buses, root, busNum);
    }

    //displays the tree
    void inOrder(Bus* r) { // Left - root - right
        if (r == NULL) 
            return;
        inOrder(r->left);
        cout << r->busNumber << " ";
        inOrder(r->right);
    }

    //find a bus in the tree
    Bus* search(Bus* r, int busNum) {
        if (r == NULL) {
            return NULL;
        } else if (r->busNumber == busNum) {
            return r;
        } else if (busNum < r->busNumber) {
            return search(r->left, busNum);
        } else {
            return search(r->right, busNum);
        }
    }

    //usable function to find bus in tree
    bool findBusInBST(int busNum) {
        Bus* result = search(root, busNum);
        return (result != NULL);
    }

    //returns the newest bus
    Bus* newestBus(Bus* r) {
        if (r == NULL) {
            return NULL;
        } else if (r->right == NULL) {
            return r;
        } else {
            return newestBus(r->right);
        }
    }

    //returns the oldest bus
    Bus* oldestBus(Bus* r) {
        if (r == NULL) {
            return NULL;
        } else if (r->left == NULL) {
            return r;
        } else {
            return oldestBus(r->left);
        }
    }

    Bus* remove(Bus* r, int busNum) {
        if (r == NULL) {
            return r;
        }
        if (busNum < r->busNumber) {
            r->left = remove(r->left, busNum);
        } else if (busNum > r->busNumber) {
            r->right = remove(r->right, busNum);
        } else {
            if (r->left == NULL && r->right == NULL) {
                delete r;
                r = NULL;
            } else if (r->left == NULL) {
                Bus* temp = r;
                r = r->right;
                delete temp;
            } else if (r->right == NULL) {
                Bus* temp = r;
                r = r->left;
                delete temp;
            } else {
                Bus* temp = oldestBus(r->left);
                r->busNumber = temp->busNumber;
                r->left = remove(r->left, temp->busNumber);
            }
        }
        return r;
    }

    void removeBusFromBST(Buses& buses, int busNum) {
        root = remove(root, busNum);
    }
    
    //returns the number of buses in the tree
    int countBusesInBST(Bus* r) {
        if (r == NULL)
            return 0;
        return 1 + countBusesInBST(r->left) + countBusesInBST(r->right);
    }

    //adds all missing buses to the tree
    void addMissingBuses(Buses& buses) {
        for (int i=0; i<buses.numberOfBuses; i++) {
            if (!findBusInBST(buses.buses[i].busNumber)) {
                AddBusToBST(buses, buses.buses[i].busNumber);
            } 
        }
    }

    void deleteExtraBuses(Buses& buses, Bus*& r) {
        if (r == nullptr) 
            return;
        deleteExtraBuses(buses, r->left);
        deleteExtraBuses(buses, r->right);
        bool found = false;
        for (int i=0; i<buses.numberOfBuses; i++) {
            if (r->busNumber == buses.buses[i].busNumber) {
                found = true;
            }
        }
        if (!found) {
            r = remove(r, r->busNumber); 
        }
    }

    //lets the user update the tree to include all buses in the Buses Array 
    void updateBST(Buses& buses) {
        addMissingBuses(buses);
        deleteExtraBuses(buses, root);
    }
}; 

int main()
{    
    //default values here
    Routes allRoutes(20);
    allRoutes.addRoute(001);
    allRoutes.routes[0].addStopLast("Main St.", "16th St.");
    allRoutes.routes[0].addStopLast("Main St.", "17th St.");
    allRoutes.routes[0].addStopLast("Main St.", "18th St.");
    
    allRoutes.addRoute(002);
    allRoutes.routes[1].addStopLast("15th St.", "Indiana St.");
    allRoutes.routes[1].addStopLast("15th St.", "Green St.");
    allRoutes.routes[1].addStopLast("15th St.", "Riley St.");

    allRoutes.addRoute(003);
    allRoutes.routes[2].addStopLast("15th St.", "Indiana St.");
    allRoutes.routes[2].addStopLast("16th St.", "Indiana St.");
    allRoutes.routes[2].addStopLast("16th St.", "Green St.");
    allRoutes.routes[2].addStopLast("Green St.", "17th St.");
    allRoutes.routes[2].addStopLast("17th St.", "Riley St.");

    Buses allBuses;
    allBuses.addBus(allRoutes.routes[0].RouteID, 001, 1500, 10000);
    allBuses.addBus(allRoutes.routes[0].RouteID, 002, 2000, 5000);
    allBuses.addBus(allRoutes.routes[1].RouteID, 003, 1000, 10000);
    allBuses.addBus(allRoutes.routes[1].RouteID, 004, 60, 7000);
    allBuses.addBus(allRoutes.routes[2].RouteID, 005, 40, 5000);
    allBuses.addBus(allRoutes.routes[2].RouteID, 006, 0, 20000);

    busParking bp;
    bp.parkBus(allBuses, 002);
    bp.parkBus(allBuses, 004);
    bp.parkBus(allBuses, 006);

    awaitingMaintenance am;
    am.addToWait(allBuses, 002);

    BusNumberBST bst;
    bst.updateBST(allBuses);

    //Title
    cout << "=================================================" << endl;
    cout << "|\t\tBUS SYSTEM MANAGEMENT\t\t|" << endl;
    cout << "=================================================" << endl;

    //menu
    bool run = true;
    while (run) {
        cout << " \t\t    MAIN MENU    \t\t " << endl;
        cout << "=================================================" << endl;
        cout << "Select an Option Number" << endl;
        cout << "1.) Exit Program" << endl;
        cout << "2.) Show All Buses" << endl;
        cout << "3.) Add Bus" << endl;
        cout << "4.) Remove Bus" << endl;
        cout << "5.) Number of Buses" << endl;
        cout << "6.) Sort Buses by Miles" << endl;
        cout << "7.) Maintenance Options" << endl;
        cout << "8.) Route Options" << endl;
        cout << "9.) Parking Options" << endl;
        cout << "10.) Bus Age Info Options" << endl;
        string userInput;
        cin >> userInput;
        if (userInput == "1") {
            cout << "=================================================" << endl;
            cout << "|\t\t    GOODBYE    \t\t\t|" << endl;
            cout << "=================================================" << endl;
            run = false;
            break;
        } else if (userInput == "2") {
            cout << "Bus List:" << endl;
            allBuses.showAllBuses();
            continue;
        } else if (userInput == "3") {
            cout << "Enter the bus number of the new bus: ";
            int newBusNumber;
            cin >> newBusNumber;
            if(cin.fail()) {
                cout << "Invalid input. Back to Menu." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cout << "Enter the route ID of the new bus: ";
            int newRouteID;
            cin >> newRouteID;
            if(cin.fail()) {
                cout << "Invalid input. Back to Menu." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cout << "Enter the miles on the new bus: ";
            int newBusMiles;
            cin >> newBusMiles;
            if(cin.fail()) {
                cout << "Invalid input. Back to Menu." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            cout << "Enter the amount of miles before maintnence is required next: ";
            int newMaxMiles;
            cin >> newMaxMiles;
            if(cin.fail()) {
                cout << "Invalid input. Back to Menu." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            allBuses.addBus(newRouteID, newBusNumber, newBusMiles, newMaxMiles);
            cout << "Bus added!" << endl;
        } else if (userInput == "4") {
            cout << "Enter a bus to be removed: ";
            int busIDToRemove;
            cin >> busIDToRemove;
            if(cin.fail()) {
                cout << "Invalid input. Back to Menu." << endl;
                cin.clear();
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                continue;
            }
            allBuses.removeBus(busIDToRemove);
        } else if(userInput == "5") {
            cout << "Number of Buses: " << allBuses.totalBuses() << endl;
        } else if(userInput == "6") {
            sortBusByMiles(allBuses);
            cout << "Bus List:" << endl;
            allBuses.showAllBuses();
        }  else if(userInput == "7") {
            bool maintenance = true;
            while (maintenance) {
                cout << " \t\tMAINTENANCE MENU\t\t " << endl;
                cout << "=================================================" << endl;
                cout << "Select an Option Number" << endl;
                cout << "1.) Exit Program" << endl;
                cout << "2.) Return to Main Menu" << endl;
                cout << "3.) Check if Bus Needs Maintenance" << endl;
                cout << "4.) Show Waitlist" << endl;
                cout << "5.) Add Bus to Waitlist" << endl;
                cout << "6.) Remove Bus From Waitlist" << endl;
                cout << "7.) Next in Line" << endl;
                cout << "8.) Total Waiting" << endl;
                string userInputM;
                cin >> userInputM;
                if (userInputM == "1") {
                    cout << "=================================================" << endl;
                    cout << "|\t\t    GOODBYE    \t\t\t|" << endl;
                    cout << "=================================================" << endl;
                    maintenance = false;
                    run = false;
                    break;
                } else if (userInputM == "2") {
                    maintenance = false;
                    break;
                } else if (userInputM == "3") {
                    int busNumber;
                    cout << "Enter bus number: ";
                    cin >> busNumber;
                    if(cin.fail()) {
                        cout << "Invalid input. Back to Menu." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    if (allBuses.needsMaintenance(busNumber) && !am.searchWaitlist(busNumber)) {
                        cout << "Bus " << busNumber << " needs maintenance. Added to the waitlist." << endl;
                        am.addToWait(allBuses, busNumber);
                    } else if (am.searchWaitlist(busNumber)) {
                        cout << "Bus " << busNumber << " needs maintenance and is already on the waitlist." << endl;
                    } else {
                        cout << "Bus " << busNumber << " does not need maintenance." << endl;
                    }
                } else if (userInputM == "4") {
                    cout << "Waitlist:" << endl;
                    am.showWaitlist();
                } else if (userInputM == "5") {
                    int busNumber;
                    cout << "Enter bus number: ";
                    cin >> busNumber;
                    if(cin.fail()) {
                        cout << "Invalid input. Back to Menu." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    am.addToWait(allBuses, busNumber);
                    cout << "Waitlist Updated." << endl;
                } else if (userInputM == "6") {
                    am.removeFromWait();
                    cout << "Waitlist updated." << endl;
                } else if (userInputM == "7") {
                    cout << "Next in line:" << endl;
                    am.getFirstInLine();
                } else if (userInputM == "8") {
                    cout << "Total Waiting: " << am.busesWaiting();
                } else {
                    cout << "Invalid Choice." << endl;
                }
            }
        } else if(userInput == "8") {
            bool route = true;
            while (route) {
                cout << " \t\t   ROUTE MENU\t\t " << endl;
                cout << "=================================================" << endl;
                cout << "Select an Option Number" << endl;
                cout << "1.) Exit Program" << endl;
                cout << "2.) Return to Main Menu" << endl;
                cout << "3.) Show All Routes" << endl;
                cout << "4.) Add Route" << endl;
                cout << "5.) Remove Route" << endl;
                cout << "6.) Total Routes" << endl;
                cout << "7.) Show Route Stops" << endl;
                cout << "8.) Add Stop to End of Route" << endl;
                cout << "9.) Add Stop to Route Before Another" << endl;
                cout << "10.) Remove Stop From Route" << endl;
                cout << "11.) Search if Stop is in Route" << endl;
                cout << "12.) Total Stops in Route" << endl;
                string userInputR;
                cin >> userInputR;
                if (userInputR == "1") {
                    cout << "=================================================" << endl;
                    cout << "|\t\t    GOODBYE    \t\t\t|" << endl;
                    cout << "=================================================" << endl;
                    run = false;
                    route = false;
                    break;
                } else if (userInputR == "2") {
                    route = false;
                    break;
                } else if (userInputR == "3") {
                    cout << "Routes:" << endl;
                    allRoutes.showAllRoutes();
                } else if (userInputR == "4") {
                    int routeID;
                    cout << "Enter new route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    allRoutes.addRoute(routeID);
                    cout << "Route added!" << endl;
                } else if (userInputR == "5") {
                    int routeID;
                    cout << "Enter Route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    allRoutes.removeRoute(routeID);
                } else if (userInputR == "6") {
                    cout << "Total Routes: " << allRoutes.totalRoutes() << endl;
                } else if (userInputR == "7") {
                    int routeID;
                    cout << "Enter Route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    int index = allRoutes.searchRoute(routeID);
                    if (index == -1) {
                        continue;
                    }
                    cout << "Route: " << routeID << " Stops:" << endl;
                    allRoutes.routes[index].displayRoute();
                } else if (userInputR == "8") {
                    int routeID;
                    cout << "Enter route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    int index = allRoutes.searchRoute(routeID);
                    if (index == -1) {
                        continue;
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    string s1, s2;
                    cout << "Enter New Street 1: ";
                    getline(cin, s1);
                    cout << "Enter New Street 2: ";
                    getline(cin, s2);
                    allRoutes.routes[index].addStopLast(s1, s2);
                    cout << "Stop added!" << endl;
                } else if (userInputR == "9") {
                    int routeID;
                    cout << "Enter New Route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    int index = allRoutes.searchRoute(routeID);
                    if (index == -1) {
                        continue;
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    string s1, s2;
                    cout << "Enter Previous Street 1: ";
                    getline(cin, s1);
                    cout << "Enter Previous Street 2: ";
                    getline(cin, s2);
                    if (!allRoutes.routes[index].searchStop(s1, s2)) {
                        cout << "Stop not found." << endl;
                        continue;
                    }
                    string news1, news2;
                    cout << "Enter New Street 1: ";
                    getline(cin, news1);
                    cout << "Enter New Street 2: ";
                    getline(cin, news2);
                    allRoutes.routes[index].addStopBefore(news1, news2, s1, s2);
                    cout << "Stop added!" << endl;
                } else if (userInputR == "10") {
                    int routeID;
                    cout << "Enter Route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    int index = allRoutes.searchRoute(routeID);
                    if (index == -1) {
                        continue;
                    }
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    string s1, s2;
                    cout << "Enter Street 1: ";
                    getline(cin, s1);
                    cout << "Enter Street 2: ";
                    getline(cin, s2);
                    allRoutes.routes[index].removeStop(s1, s2);
                } else if (userInputR == "11") {
                    int routeID;
                    cout << "Enter Route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    int index = allRoutes.searchRoute(routeID);
                    if (index == -1) {
                        continue;
                    }
                    string s1, s2;
                    cin.ignore(numeric_limits<streamsize>::max(), '\n');
                    cout << "Enter Street 1: ";
                    getline(cin, s1);
                    cout << "Enter Street 2: ";
                    getline(cin, s2);
                    if (allRoutes.routes[index].searchStop(s1, s2)) {
                        cout << "Route " << routeID << " stop: " << s1 << " and " << s2 << " exists" << endl;
                    } else {
                        cout << "Route " << routeID << " stop: " << s1 << " and " << s2 << " does not exist" << endl;
                    }
                } else if (userInputR == "12") {
                    int routeID;
                    cout << "Enter Route ID: ";
                    cin >> routeID;
                    if(cin.fail()) {
                        cout << "Invalid input." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    int index = allRoutes.searchRoute(routeID);
                    if (index == -1) {
                        continue;
                    }
                    cout << "Total Stops in Route " << routeID << ": " << allRoutes.routes[index].totalStops() << endl;
                } else {
                    cout << "Invalid Choice." << endl;
                }
            }
        } else if(userInput == "9") {
            bool parking = true;
            while (parking) {
                cout << " \t\t  PARKING MENU\t\t " << endl;
                cout << "=================================================" << endl;
                cout << "Select an Option Number" << endl;
                cout << "1.) Exit Program" << endl;
                cout << "2.) Return to Main Menu" << endl;
                cout << "3.) Show All Parked Buses" << endl;
                cout << "4.) Park Bus" << endl;
                cout << "5.) Leave Lot" << endl;
                cout << "6.) Available Spaces in Lot" << endl;
                cout << "7.) Next Bus to Leave lot" << endl;
                cout << "8.) Number of Buses Ahead" << endl;
                string userInputP;
                cin >> userInputP;
                if (userInputP == "1") {
                    cout << "=================================================" << endl;
                    cout << "|\t\t    GOODBYE    \t\t\t|" << endl;
                    cout << "=================================================" << endl;
                    run = false;
                    parking = false;
                    break;
                } else if (userInputP == "2") {
                    parking = false;
                    break;
                } else if (userInputP == "3") {
                    cout << "Parked Buses:" << endl;
                    bp.showParked();
                } else if (userInputP == "4") {
                    int busNumber;
                    cout << "Enter bus number: ";
                    cin >> busNumber;
                    if(cin.fail()) {
                        cout << "Invalid input. Back to Menu." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    bp.parkBus(allBuses, busNumber);
                } else if (userInputP == "5") {
                    bp.LeaveLot();
                    cout << "Bus left." << endl;
                } else if (userInputP == "6") {
                    cout << "Available Parking Spaces: " << bp.availableSpaces() << endl;
                } else if (userInputP == "7") {
                    cout << "Next Bus to Leave:" << endl;
                    bp.nextToLeave();
                } else if (userInputP == "8") {
                    int busNumber;
                    cout << "Enter bus number: ";
                    cin >> busNumber;
                    if(cin.fail()) {
                        cout << "Invalid input. Back to Menu." << endl;
                        cin.clear();
                        cin.ignore(numeric_limits<streamsize>::max(), '\n');
                        continue;
                    }
                    cout << "Buses Ahead: " << bp.busesAhead(allBuses, busNumber) << endl;
                } else {
                    cout << "Invalid Choice." << endl;
                }
            }
        } else if (userInput == "10") {
            bool age = true;
            while (age) {
                cout << " \t\tBST BUS AGE MENU\t\t " << endl;
                cout << "=================================================" << endl;
                cout << "Select an Option Number" << endl;
                cout << "1.) Exit Program" << endl;
                cout << "2.) Return to Main Menu" << endl;
                cout << "3.) Update Binary Search tree" << endl;
                cout << "4.) Oldest Bus" << endl;
                cout << "5.) Newest Bus" << endl;
                string userInputA;
                cin >> userInputA;
                if (userInputA == "1") {
                    cout << "=================================================" << endl;
                    cout << "|\t\t    GOODBYE    \t\t\t|" << endl;
                    cout << "=================================================" << endl;
                    run = false;
                    age = false;
                    break;
                } else if (userInputA == "2") {
                    age = false;
                    break;
                } else if (userInputA == "3") {
                    bst.updateBST(allBuses);
                    cout << "BST updated." << endl;
                } else if (userInputA == "4") {
                    cout << "Oldest: " << bst.oldestBus(bst.root)->busNumber << endl;
                } else if (userInputA == "5") {
                    cout << "Newest: " << bst.newestBus(bst.root)->busNumber << endl;
                } else {
                    cout << "Invalid Choice." << endl;
                }
            }
        } else {
           cout << "Invalid Choice." << endl;
        }
    }

    return 0;
}