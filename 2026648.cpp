#include <iostream>
#include <string>
#include <fstream>     
using namespace std;

//declaring constant values that will be used later on 
const int MAX_USERS = 100;
const int MAX_TRIPS = 100;
const int MAX_PLAN  = 20;      

const int PENDING  = 0;        
const int APPROVED = 1;
const int REJECTED = 2;

//function prototypes
void printLine();
string statusText(int status);
int readInt();
double calculateCost(double price, int seats);
int binarySearchTrip(int tripId[], int low, int high, int target);
bool loadUsers(string userId[], string userPass[], string userName[], char userRole[],
               int& userCount);
void saveUsers(string userId[], string userPass[], string userName[], char userRole[],
               int userCount);
bool loadTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
               int tripSeats[], string tripSeller[], int tripStatus[], int& tripCount);
void saveTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
               int tripSeats[], string tripSeller[], int tripStatus[], int tripCount);
bool loadBookings(int bookings[][MAX_TRIPS], int userCount, int tripCount);
void saveBookings(int bookings[][MAX_TRIPS], int userCount, int tripCount);
int login(string id, string pass, char role, string userId[], string userPass[],
          char userRole[], int userCount);
bool registerAccount(char role, string userId[], string userPass[], string userName[],
                     char userRole[], int& userCount);
void roleMenu(char role, string userId[], string userPass[], string userName[],
              char userRole[], int& userCount, int tripId[], string tripName[],
              string tripDest[], double tripPrice[], int tripSeats[], string tripSeller[],int tripStatus[], int& tripCount, int bookings[][MAX_TRIPS]);

//declaration of functions 
string toLowerCase(string word);
void viewTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
               int tripSeats[], string tripSeller[], int tripStatus[], int tripCount);
void searchByDestination(string dest, int tripId[], string tripName[], string tripDest[],
                         double tripPrice[], int tripSeats[], string tripSeller[],
                         int tripStatus[], int tripCount);
void setPriorities(double& budget, string& favDest);
void writeReceipt(string userName, string tripName, int seats, double total);
bool bookTrip(int userIndex, string userName[], int tripId[], string tripName[],
              double tripPrice[], int tripSeats[], int tripStatus[], int tripCount,
              int bookings[][MAX_TRIPS]);
bool cancelBooking(int userIndex, int tripId[], string tripName[], int tripSeats[],
                   int tripCount, int bookings[][MAX_TRIPS]);
void myBookings(int userIndex, int tripId[], string tripName[], double tripPrice[],
                int tripCount, int bookings[][MAX_TRIPS]);
void swapInt(int* a, int* b);
void quickSortByPrice(int order[], double tripPrice[], int low, int high);
void showSortedByPrice(int tripId[], string tripName[], string tripDest[], double tripPrice[],
                       int tripSeats[], int tripStatus[], int tripCount);
void planTripsRecursive(int pos, int candCount, int cand[], double tripPrice[],
                        double remaining, double spent, bool chosen[],
                        bool best[], double& bestSpent);
void planTrips(double budget, int tripId[], string tripName[], string tripDest[],
               double tripPrice[], int tripSeats[], int tripStatus[], int tripCount);
void userMenu(int userIndex, string userName[], int userCount, int tripId[],
              string tripName[], string tripDest[], double tripPrice[], int tripSeats[],
              string tripSeller[], int tripStatus[], int tripCount, int bookings[][MAX_TRIPS]);

// declared functions for the seller section 
void removeTripAt(int index, int tripId[], string tripName[], string tripDest[],
                  double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                  int& tripCount, int bookings[][MAX_TRIPS], int userCount);
int seatsBookedOnTrip(int bookings[][MAX_TRIPS], int u, int tripIndex);
void viewMyTrips(string sellerId, int tripId[], string tripName[], string tripDest[],
                 double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                 int tripCount);
bool addTrip(string sellerId, int tripId[], string tripName[], string tripDest[],
             double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
             int& tripCount);
bool editTrip(string sellerId, int tripId[], string tripName[], double tripPrice[],
              int tripSeats[], string tripSeller[], int tripStatus[], int tripCount);
bool deleteTrip(string sellerId, int tripId[], string tripName[], string tripDest[],
                double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                int& tripCount, int bookings[][MAX_TRIPS], int userCount);
void viewBookings(string sellerId, string userName[], int userCount, int tripId[],
                  string tripName[], double tripPrice[], string tripSeller[], int tripCount,
                  int bookings[][MAX_TRIPS]);
void sellerMenu(int sellerIndex, string userId[], string userName[], int userCount,
                int tripId[], string tripName[], string tripDest[], double tripPrice[],
                int tripSeats[], string tripSeller[], int tripStatus[], int& tripCount,
                int bookings[][MAX_TRIPS]);

// Function prototype: Applies a percentage discount to a trip's price.
void applyDiscount(double* price, double percent);
double totalRevenue(int bookings[][MAX_TRIPS], double tripPrice[],
                    int userCount, int tripCount, int t);
void viewAllUsers(string userId[], string userName[], char userRole[], int userCount);
void viewAllTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
                  int tripSeats[], string tripSeller[], int tripStatus[], int tripCount);
bool reviewTrips(int tripId[], string tripName[], string tripSeller[], int tripStatus[],
                 int tripCount);
void viewReports(char userRole[], int userCount, int tripSeats[], double tripPrice[],
                 int tripStatus[], int tripCount, int bookings[][MAX_TRIPS]);
bool discountTrip(int tripId[], string tripName[], double tripPrice[], int tripCount);
bool deleteAnyTrip(int tripId[], string tripName[], string tripDest[], double tripPrice[],
                   int tripSeats[], string tripSeller[], int tripStatus[], int& tripCount,
                   int bookings[][MAX_TRIPS], int userCount);
bool deleteAccount(string userId[], string userPass[], string userName[], char userRole[],
                   int& userCount, int tripId[], string tripName[], string tripDest[],
                   double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                   int& tripCount, int bookings[][MAX_TRIPS]);
void adminMenu(int adminIndex, string userId[], string userPass[], string userName[],
               char userRole[], int& userCount, int tripId[], string tripName[],
               string tripDest[], double tripPrice[], int tripSeats[], string tripSeller[],
               int tripStatus[], int& tripCount, int bookings[][MAX_TRIPS]);
// Prints a horizontal separator line to make the output easier to read.
void printLine() {
    cout << "----------------------------------------" << endl;
}

string statusText(int status) {
    switch (status) {
        case PENDING:  return "Pending";
        case APPROVED: return "Approved";
        case REJECTED: return "Rejected";
        default:       return "Unknown";
    }
}

int readInt() {
    string text;
    while (true) {
        cin >> text;
        bool ok = true;
        int start = 0;
      // If the first character is '-', allow it as a negative sign.
        if (text[0] == '-') start = 1;                 // allow a minus sign
        int len = text.length();
        if (len == start || len > 9) ok = false;
        for (int i = start; i < len && ok; i++) {
            if (text[i] < '0' || text[i] > '9') ok = false;
        }
        if (ok) {
            int number = 0;
            for (int i = start; i < len; i++) {
                number = number * 10 + (text[i] - '0');
            }
            if (start == 1) number = -number;
            return number;
        }
        cout << "Please enter a valid number: ";
    }
}

double calculateCost(double price, int seats) {
    return price * seats;
}

int binarySearchTrip(int tripId[], int low, int high, int target) {
    if (low > high) return -1;                         // base case: not found
    int mid = (low + high) / 2;
    if (tripId[mid] == target) return mid;             // base case: found
    if (target < tripId[mid])
        return binarySearchTrip(tripId, low, mid - 1, target);
    return binarySearchTrip(tripId, mid + 1, high, target);
}
bool loadUsers(string userId[], string userPass[], string userName[], char userRole[],
               int& userCount) {
    ifstream fin("data/users.txt");
    if (!fin) return false;                            // file missing
    int count = 0;
    while (count < MAX_USERS &&
           fin >> userId[count] >> userPass[count] >> userName[count] >> userRole[count]) {
        count++;
    }
    fin.close();
    if (count == 0) return false;                      // empty file
    userCount = count;
    return true;
}

void saveUsers(string userId[], string userPass[], string userName[], char userRole[],
               int userCount) {
    ofstream fout("data/users.txt");
    if (!fout) {
        cout << "Could not save users.txt (is the data folder there?)" << endl;
        return;
    }
    for (int i = 0; i < userCount; i++) {
        fout << userId[i] << " " << userPass[i] << " " << userName[i]
             << " " << userRole[i] << endl;
    }
    fout.close();
}

bool loadTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
               int tripSeats[], string tripSeller[], int tripStatus[], int& tripCount) {
    ifstream fin("data/trips.txt");
    if (!fin) return false;
    int count = 0;
    while (count < MAX_TRIPS &&
           fin >> tripId[count] >> tripName[count] >> tripDest[count] >> tripPrice[count]
               >> tripSeats[count] >> tripSeller[count] >> tripStatus[count]) {
        count++;
    }
    fin.close();
    tripCount = count;
    return true;
}

void saveTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
               int tripSeats[], string tripSeller[], int tripStatus[], int tripCount) {
    ofstream fout("data/trips.txt");
    if (!fout) {
        cout << "Could not save trips.txt" << endl;
        return;
    }
    for (int i = 0; i < tripCount; i++) {
        fout << tripId[i] << " " << tripName[i] << " " << tripDest[i] << " "
             << tripPrice[i] << " " << tripSeats[i] << " " << tripSeller[i] << " "
             << tripStatus[i] << endl;
    }
    fout.close();
}

bool loadBookings(int bookings[][MAX_TRIPS], int userCount, int tripCount) {
    ifstream fin("data/bookings.txt");
    if (!fin) return false;
    for (int u = 0; u < MAX_USERS; u++)
        for (int t = 0; t < MAX_TRIPS; t++)
            bookings[u][t] = 0;
    int u, t, seats;
    while (fin >> u >> t >> seats) {
        if (u >= 0 && u < userCount && t >= 0 && t < tripCount && seats > 0) {
            bookings[u][t] = seats;
        }
    }
    fin.close();
    return true;
}

void saveBookings(int bookings[][MAX_TRIPS], int userCount, int tripCount) {
    ofstream fout("data/bookings.txt");
    if (!fout) {
        cout << "Could not save bookings.txt" << endl;
        return;
    }
    for (int u = 0; u < userCount; u++) {
        for (int t = 0; t < tripCount; t++) {
            if (bookings[u][t] > 0) {
                fout << u << " " << t << " " << bookings[u][t] << endl;
            }
        }
    }
    fout.close();
  
  int login(string id, string pass, char role, string userId[], string userPass[],
          char userRole[], int userCount) {
    for (int i = 0; i < userCount; i++) {
        if (userId[i] == id && userPass[i] == pass && userRole[i] == role) {
            return i;
        }
    }
    return -1;
}
}

bool registerAccount(char role, string userId[], string userPass[], string userName[],
                     char userRole[], int& userCount) {
    if (userCount >= MAX_USERS) {
        cout << "Storage is full. Cannot register." << endl;
        return false;
    }
    string id, pass, name;
    cout << "Choose an id (no spaces): ";
    cin >> id;
    for (int i = 0; i < userCount; i++) {
        if (userId[i] == id) {
            cout << "This id is already taken." << endl;
            return false;
        }
    }
    cout << "Choose a password: ";
    cin >> pass;
    cout << "Enter your name (use _ instead of spaces): ";
    cin >> name;

    userId[userCount] = id;
    userPass[userCount] = pass;
    userName[userCount] = name;
    userRole[userCount] = role;
    userCount++;
    cout << "Account created! You can log in now." << endl;
    return true;
}
void roleMenu(char role, string userId[], string userPass[], string userName[],
              char userRole[], int& userCount, int tripId[], string tripName[],
              string tripDest[], double tripPrice[], int tripSeats[], string tripSeller[],
              int tripStatus[], int& tripCount, int bookings[][MAX_TRIPS]) {
    int choice;
    do {
        string title = (role == 'U') ? "USER" : (role == 'S') ? "SELLER" : "ADMIN";
        cout << endl << "========== " << title << " ==========" << endl;
        cout << "1. Login" << endl;
        cout << "2. Register" << endl;
        cout << "3. Back" << endl;
        cout << "Enter your choice: ";
        choice = readInt();

        switch (choice) {
            case 1: {
                string id, pass;
                cout << "Enter id: ";
                cin >> id;
                cout << "Enter password: ";
                cin >> pass;
                int idx = login(id, pass, role, userId, userPass, userRole, userCount);
                if (idx == -1) {
                    cout << "Wrong id or password." << endl;
                } else if (role == 'U') {
                    userMenu(idx, userName, userCount, tripId, tripName, tripDest, tripPrice,
                             tripSeats, tripSeller, tripStatus, tripCount, bookings);
                } else if (role == 'S') {
                    sellerMenu(idx, userId, userName, userCount, tripId, tripName, tripDest,
                               tripPrice, tripSeats, tripSeller, tripStatus, tripCount, bookings);
                } else {
                    adminMenu(idx, userId, userPass, userName, userRole, userCount, tripId,
                              tripName, tripDest, tripPrice, tripSeats, tripSeller,
                              tripStatus, tripCount, bookings);
                }
                break;
            }
            case 2:
                if (role == 'A') {
                    cout << "Admins cannot register. Admin accounts are added by hand." << endl;
                } else if (registerAccount(role, userId, userPass, userName, userRole, userCount)) {
                    saveUsers(userId, userPass, userName, userRole, userCount);
                }
                break;
            case 3:
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 3);
}
int main() {
    // Sample data is used only if the data files are missing or empty.
    string userId[MAX_USERS]   = {"admin", "ali", "sarah", "ahmed", "hunza_travels", "north_tours"};
    string userPass[MAX_USERS] = {"admin123", "ali123", "sarah123", "ahmed123", "seller123", "seller456"};
    string userName[MAX_USERS] = {"Admin", "Ali", "Sarah", "Ahmed", "Hunza_Travels", "North_Tours"};
    char   userRole[MAX_USERS] = {'A', 'U', 'U', 'U', 'S', 'S'};
    int userCount = 6;

    int    tripId[MAX_TRIPS]     = {101, 102, 103, 104};
    string tripName[MAX_TRIPS]   = {"Hunza_Valley_Tour", "Naran_Kaghan_Trip", "Swat_Weekend", "Fairy_Meadows_Trek"};
    string tripDest[MAX_TRIPS]   = {"Hunza", "Naran", "Swat", "Fairy_Meadows"};
    double tripPrice[MAX_TRIPS]  = {18000, 14000, 9500, 16500};
    int    tripSeats[MAX_TRIPS]  = {12, 10, 8, 6};
    string tripSeller[MAX_TRIPS] = {"hunza_travels", "north_tours", "hunza_travels", "north_tours"};
    int    tripStatus[MAX_TRIPS] = {APPROVED, APPROVED, APPROVED, PENDING};
    int tripCount = 4;

  //created a function for bookings 
 static int bookings[MAX_USERS][MAX_TRIPS] = {0};

    if (!loadUsers(userId, userPass, userName, userRole, userCount))
        cout << "users.txt not found, using sample users." << endl;
    if (!loadTrips(tripId, tripName, tripDest, tripPrice, tripSeats, tripSeller,
                   tripStatus, tripCount))
        cout << "trips.txt not found, using sample trips." << endl;
    loadBookings(bookings, userCount, tripCount);

    int choice;
    do {
        cout << endl << "~~~~~~~~ TRIP MANAGEMENT SYSTEM ~~~~~~~~" << endl;
        cout << "1. User" << endl;  //created a menu for the selection of roles
        cout << "2. Seller" << endl;
        cout << "3. Admin" << endl;
        cout << "4. Exit" << endl;
        cout << "Enter your choice: ";
        choice = readInt();

        switch (choice) {
            case 1:
                roleMenu('U', userId, userPass, userName, userRole, userCount, tripId, tripName,
                         tripDest, tripPrice, tripSeats, tripSeller, tripStatus, tripCount, bookings);
                break;
            case 2:
                roleMenu('S', userId, userPass, userName, userRole, userCount, tripId, tripName,
                         tripDest, tripPrice, tripSeats, tripSeller, tripStatus, tripCount, bookings);
                break;
            case 3:
                roleMenu('A', userId, userPass, userName, userRole, userCount, tripId, tripName,
                         tripDest, tripPrice, tripSeats, tripSeller, tripStatus, tripCount, bookings);
                break;
            case 4:
                
                saveUsers(userId, userPass, userName, userRole, userCount);
                saveTrips(tripId, tripName, tripDest, tripPrice, tripSeats, tripSeller,
                          tripStatus, tripCount);
                saveBookings(bookings, userCount, tripCount);
                cout << "Data saved. Goodbye!" << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 4);

    return 0;
}


string toLowerCase(string word) {
    for (int i = 0; i < (int)word.length(); i++) {
        if (word[i] >= 'A' && word[i] <= 'Z') word[i] = word[i] + 32;
    }
    return word;
}

//created a function for viewing the trips after they are approved by the admin 
void viewTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
               int tripSeats[], string tripSeller[], int tripStatus[], int tripCount) {
    bool any = false;
    cout << "======== AVAILABLE TRIPS ========" << endl;
    for (int i = 0; i < tripCount; i++) {
        if (tripStatus[i] == APPROVED) {
            cout << "Trip id:     " << tripId[i] << endl;
            cout << "Name:        " << tripName[i] << endl;
            cout << "Destination: " << tripDest[i] << endl;
            cout << "Price:       " << tripPrice[i] << endl;
            cout << "Seats left:  " << tripSeats[i] << endl;
            cout << "Seller:      " << tripSeller[i] << endl;
            printLine();
            any = true;
        }
    }
    if (!any) cout << "No trips available." << endl;
}

//the user will enter the destination and we will provide the information regarding the availability 
void searchByDestination(string dest, int tripId[], string tripName[], string tripDest[],
                         double tripPrice[], int tripSeats[], string tripSeller[],
                         int tripStatus[], int tripCount) {
    bool any = false;
    for (int i = 0; i < tripCount; i++) {
        if (toLowerCase(tripDest[i]) == toLowerCase(dest) && tripStatus[i] == APPROVED) {
            cout << tripId[i] << "  " << tripName[i] << "  " << tripPrice[i]
                 << "  " << tripSeats[i] << " seats  seller: " << tripSeller[i] << endl;
            any = true;
        }
    }
    if (!any) cout << "No trips available for " << dest << "." << endl;
}

//setting the priorities of the user 
void setPriorities(double& budget, string& favDest) {
    cout << "Enter your budget: ";
    int b = readInt();
    while (b <= 0) {
        cout << "Budget must be more than 0: ";
        b = readInt();
    }
    budget = b;
    cout << "Enter your favourite destination: ";
    cin >> favDest;
    cout << "Priorities saved." << endl;
}


void writeReceipt(string userName, string tripName, int seats, double total) {
    ofstream fout("data/receipts.txt", ios::app);
    if (!fout) return;
    fout << "User: " << userName << " | Trip: " << tripName << " | Seats: "
         << seats << " | Total: " << total << endl;
    fout.close();
}

 // handling the complete booking process for a user
bool bookTrip(int userIndex, string userName[], int tripId[], string tripName[],
              double tripPrice[], int tripSeats[], int tripStatus[], int tripCount,
              int bookings[][MAX_TRIPS]) {
    cout << "Enter the trip id to book: ";
    int id = readInt();
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1 || tripStatus[idx] != APPROVED) {
        cout << "Trip not found." << endl;
        return false;
    }
    if (tripSeats[idx] == 0) {
        cout << "Sorry, this trip is full." << endl;
        return false;
    }
    cout << "Seats left: " << tripSeats[idx] << ". How many seats? ";
    int seats = readInt();
    if (seats <= 0 || seats > tripSeats[idx]) {
        cout << "Invalid number of seats." << endl;
        return false;
    }
    double total = calculateCost(tripPrice[idx], seats);
    tripSeats[idx] -= seats;
    bookings[userIndex][idx] += seats;
    writeReceipt(userName[userIndex], tripName[idx], seats, total);
    cout << "Booked " << seats << " seat(s) on " << tripName[idx] << endl;
    cout << "Total cost: " << total << endl;
    return true;
}

//created a function that will return true or false through the "cancel booking function"
//here the binary search will check the array 
bool cancelBooking(int userIndex, int tripId[], string tripName[], int tripSeats[],
                   int tripCount, int bookings[][MAX_TRIPS]) {
    cout << "Enter the trip id to cancel: ";
    int id = readInt();
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1 || bookings[userIndex][idx] == 0) {
        cout << "You have no booking on this trip." << endl;
        return false;
    }
    int seats = bookings[userIndex][idx];
    tripSeats[idx] += seats;                    
    bookings[userIndex][idx] = 0;                      
    cout << "Cancelled " << seats << " seat(s) on " << tripName[idx] << endl;
    return true;
}

void myBookings(int userIndex, int tripId[], string tripName[], double tripPrice[],
                int tripCount, int bookings[][MAX_TRIPS]) {
    double total = 0;
    bool any = false;
    cout << "======== MY BOOKINGS ========" << endl;
    for (int t = 0; t < tripCount; t++) {
        if (bookings[userIndex][t] > 0) {
            double cost = calculateCost(tripPrice[t], bookings[userIndex][t]);
            cout << tripId[t] << "  " << tripName[t] << "  seats: "
                 << bookings[userIndex][t] << "  cost: " << cost << endl;
            total += cost;
            any = true;
        }
    }
    if (!any) cout << "You have no bookings." << endl;
    else cout << "Total spent: " << total << endl;
}


void swapInt(int* a, int* b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}
// Recursively sorts an array  based on tripPrice
void quickSortByPrice(int order[], double tripPrice[], int low, int high) {
    if (low >= high) return;                           // base case
    double pivot = tripPrice[order[high]];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        if (tripPrice[order[j]] <= pivot) {
            i++;
            swapInt(&order[i], &order[j]);
        }
    }
    swapInt(&order[i + 1], &order[high]);
    quickSortByPrice(order, tripPrice, low, i);
    quickSortByPrice(order, tripPrice, i + 2, high);
}

//sorts them by price 
void showSortedByPrice(int tripId[], string tripName[], string tripDest[], double tripPrice[],
                       int tripSeats[], int tripStatus[], int tripCount) {
    int order[MAX_TRIPS];
    int n = 0;
    for (int i = 0; i < tripCount; i++) {
        if (tripStatus[i] == APPROVED) {
            order[n] = i;
            n++;
        }
    }
    if (n == 0) {
        cout << "No trips available." << endl;
        return;
    }
    quickSortByPrice(order, tripPrice, 0, n - 1);
    cout << "======== TRIPS BY PRICE (LOW TO HIGH) ========" << endl;
    for (int k = 0; k < n; k++) {
        int i = order[k];
        cout << tripPrice[i] << "  " << tripId[i] << "  " << tripName[i]
             << "  (" << tripDest[i] << ")  " << tripSeats[i] << " seats" << endl;
    }
}


void planTripsRecursive(int pos, int candCount, int cand[], double tripPrice[],
                        double remaining, double spent, bool chosen[],
                        bool best[], double& bestSpent) {
    if (pos == candCount) {                            // base case
        if (spent > bestSpent) {
            bestSpent = spent;
            for (int i = 0; i < candCount; i++) best[i] = chosen[i];
        }
        return;
    }
    chosen[pos] = false;                               // choice 1: skip
    planTripsRecursive(pos + 1, candCount, cand, tripPrice, remaining, spent,
                       chosen, best, bestSpent);

    double price = tripPrice[cand[pos]];
    if (price <= remaining) {                          // choice 2: take
        chosen[pos] = true;
        planTripsRecursive(pos + 1, candCount, cand, tripPrice, remaining - price,
                           spent + price, chosen, best, bestSpent);
        chosen[pos] = false;
    }
}
// Prepares eligible trips and displays the trip plan within a user's budget
void planTrips(double budget, int tripId[], string tripName[], string tripDest[],
               double tripPrice[], int tripSeats[], int tripStatus[], int tripCount) {
    int cand[MAX_PLAN];
    int candCount = 0;
    for (int i = 0; i < tripCount && candCount < MAX_PLAN; i++) {
        if (tripStatus[i] == APPROVED && tripSeats[i] > 0 && tripPrice[i] <= budget) {
            cand[candCount] = i;
            candCount++;
        }
    }
    if (candCount == 0) {
        cout << "No trips fit in a budget of " << budget << endl;
        return;
    }
    bool chosen[MAX_PLAN] = {false};
    bool best[MAX_PLAN] = {false};
    double bestSpent = 0;
    planTripsRecursive(0, candCount, cand, tripPrice, budget, 0, chosen, best, bestSpent);

    cout << "Best plan for a budget of " << budget << " (1 seat each):" << endl;
    printLine();
    for (int i = 0; i < candCount; i++) {
        if (best[i]) {
            int t = cand[i];
            cout << tripId[t] << "  " << tripName[t] << "  (" << tripDest[t]
                 << ")  " << tripPrice[t] << endl;
        }
    }
    printLine();
    cout << "Total: " << bestSpent << "   Left over: " << budget - bestSpent << endl;
}
//displaying user menu
void userMenu(int userIndex, string userName[], int userCount, int tripId[],
              string tripName[], string tripDest[], double tripPrice[], int tripSeats[],
              string tripSeller[], int tripStatus[], int tripCount, int bookings[][MAX_TRIPS]) {
    double budget = 0;
    string favDest = "";
    int choice;
    cout << "Welcome, " << userName[userIndex] << "!" << endl;
    do {
        cout << endl << "========== USER MENU ==========" << endl;
        cout << "1. View trips" << endl;
        cout << "2. Search by destination" << endl;
        cout << "3. Set priorities" << endl;
        cout << "4. Book a trip" << endl;
        cout << "5. Cancel a booking" << endl;
        cout << "6. My bookings" << endl;
        cout << "7. Sort trips by price" << endl;
        cout << "8. Plan trips within budget" << endl;
        cout << "9. Logout" << endl;
        cout << "Enter your choice: ";
        choice = readInt();

        switch (choice) {
            case 1:
                viewTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                          tripSeller, tripStatus, tripCount);
                break;
            case 2: {
                string dest;
                if (favDest != "") {
                    cout << "Showing your favourite destination: " << favDest << endl;
                    dest = favDest;
                } else {
                    cout << "Enter the destination: ";
                    cin >> dest;
                }
                searchByDestination(dest, tripId, tripName, tripDest, tripPrice,
                                    tripSeats, tripSeller, tripStatus, tripCount);
                break;
            }
            case 3:
                setPriorities(budget, favDest);
                break;
            case 4:
                if (bookTrip(userIndex, userName, tripId, tripName, tripPrice, tripSeats,
                             tripStatus, tripCount, bookings)) {
                    saveTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                              tripSeller, tripStatus, tripCount);
                    saveBookings(bookings, userCount, tripCount);
                }
                break;
            case 5:
                if (cancelBooking(userIndex, tripId, tripName, tripSeats, tripCount, bookings)) {
                    saveTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                              tripSeller, tripStatus, tripCount);
                    saveBookings(bookings, userCount, tripCount);
                }
                break;
            case 6:
                myBookings(userIndex, tripId, tripName, tripPrice, tripCount, bookings);
                break;
            case 7:
                showSortedByPrice(tripId, tripName, tripDest, tripPrice, tripSeats,
                                  tripStatus, tripCount);
                break;
            case 8:
                if (budget <= 0) {
                    cout << "Enter your budget: ";
                    budget = readInt();
                }
                planTrips(budget, tripId, tripName, tripDest, tripPrice, tripSeats,
                          tripStatus, tripCount);
                break;
            case 9:
                cout << "Logging out..." << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
    } while (choice != 9);
}
// Deletes a trip at a given index
void removeTripAt(int index, int tripId[], string tripName[], string tripDest[],
          double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
          int& tripCount, int bookings[][MAX_TRIPS], int userCount) {
// Shift trip details one position to the left to overwrite the deleted trip        
    for (int j = index; j < tripCount - 1; j++) {
        tripId[j]     = tripId[j + 1];
        tripName[j]   = tripName[j + 1];
        tripDest[j]   = tripDest[j + 1];
        tripPrice[j]  = tripPrice[j + 1];
        tripSeats[j]  = tripSeats[j + 1];
        tripSeller[j] = tripSeller[j + 1];
        tripStatus[j] = tripStatus[j + 1];
        for (int u = 0; u < userCount; u++) {
           bookings[u][j] = bookings[u][j + 1];
        }
    }
    for (int u = 0; u < userCount; u++) {
        bookings[u][tripCount - 1] = 0;                // clear old last column
    }
    tripCount--;
}

int seatsBookedOnTrip(int bookings[][MAX_TRIPS], int u, int tripIndex) {
    if (u < 0) return 0;                               // base case
    return bookings[u][tripIndex] + seatsBookedOnTrip(bookings, u - 1, tripIndex);
}

// viewing trips
void viewMyTrips(string sellerId, int tripId[], string tripName[], string tripDest[],
                 double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                 int tripCount) {
    bool any = false;
    cout << "======== MY TRIPS ========" << endl;
    for (int i = 0; i < tripCount; i++) {
        if (tripSeller[i] == sellerId) {
            cout << "Trip id:     " << tripId[i] << endl;
            cout << "Name:        " << tripName[i] << endl;
            cout << "Destination: " << tripDest[i] << endl;
            cout << "Price:       " << tripPrice[i] << endl;
            cout << "Seats:       " << tripSeats[i] << endl;
            cout << "Status:      " << statusText(tripStatus[i]) << endl;
            printLine();
            any = true;
        }
    }
    if (!any) cout << "You have not added any trips yet." << endl;
}

// Adding trips
bool addTrip(string sellerId, int tripId[], string tripName[], string tripDest[],
             double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
             int& tripCount) {
    if (tripCount >= MAX_TRIPS) {
        cout << "Storage is full." << endl;
        return false;
    }
    string name, dest;
    cout << "Enter the trip name (use _ instead of spaces): ";
    cin >> name;
    cout << "Enter the destination: ";
    cin >> dest;
    cout << "Enter the price: ";
    int price = readInt();
    while (price <= 0) {
        cout << "Price must be more than 0: ";
        price = readInt();
    }
    cout << "Enter the available seats: ";
    int seats = readInt();
    while (seats <= 0) {
        cout << "Seats must be more than 0: ";
        seats = readInt();
    }

    int newId;
    if (tripCount == 0) newId = 101;
    else newId = tripId[tripCount - 1] + 1;            // keeps ids in order

    tripId[tripCount] = newId;
    tripName[tripCount] = name;
    tripDest[tripCount] = dest;
    tripPrice[tripCount] = price;
    tripSeats[tripCount] = seats;
    tripSeller[tripCount] = sellerId;
    tripStatus[tripCount] = PENDING;
    tripCount++;

    cout << "Trip added! New trip id: " << newId << endl;
    cout << "Status: Pending (waiting for admin approval)" << endl;
    return true;
}


bool editTrip(string sellerId, int tripId[], string tripName[], double tripPrice[],
              int tripSeats[], string tripSeller[], int tripStatus[], int tripCount) {
    cout << "Enter the trip id to edit: ";
    int id = readInt();
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1) {
        cout << "Trip not found." << endl;
        return false;
    }
    if (tripSeller[idx] != sellerId) {
        cout << "This trip does not belong to you." << endl;
        return false;
    }
    double* pricePtr = &tripPrice[idx];                // pointers to the real values
    int* seatsPtr = &tripSeats[idx];

    cout << "Current price: " << *pricePtr << ". Enter new price: ";
    int newPrice = readInt();
    cout << "Current seats: " << *seatsPtr << ". Enter new seats: ";
    int newSeats = readInt();
    if (newPrice <= 0 || newSeats < 0) {
        cout << "Invalid price or seats. Nothing changed." << endl;
        return false;
    }
    *pricePtr = newPrice;
    *seatsPtr = newSeats;
    tripStatus[idx] = PENDING;                         // admin must check again
    cout << "Trip " << tripName[idx] << " updated. Status is now Pending." << endl;
    return true;
}

//adding functions
bool deleteTrip(string sellerId, int tripId[], string tripName[], string tripDest[],
                double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                int& tripCount, int bookings[][MAX_TRIPS], int userCount) {
    cout << "Enter the trip id to delete: ";
    int id = readInt();
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1) {
        cout << "Trip not found." << endl;
        return false;
    }
    if (tripSeller[idx] != sellerId) {
        cout << "This trip does not belong to you." << endl;
        return false;
    }
    if (seatsBookedOnTrip(bookings, userCount - 1, idx) > 0) {
        cout << "This trip has bookings, so it cannot be deleted." << endl;
        return false;
    }
    string name = tripName[idx];
    removeTripAt(idx, tripId, tripName, tripDest, tripPrice, tripSeats, tripSeller,
                 tripStatus, tripCount, bookings, userCount);
    cout << "Trip " << name << " deleted." << endl;
    return true;
}

void viewBookings(string sellerId, string userName[], int userCount, int tripId[],
                  string tripName[], double tripPrice[], string tripSeller[], int tripCount,
                  int bookings[][MAX_TRIPS]) {
    double revenue = 0;
    bool any = false;
    cout << "======== BOOKINGS ON MY TRIPS ========" << endl;
    for (int t = 0; t < tripCount; t++) {
        if (tripSeller[t] != sellerId) continue;
        for (int u = 0; u < userCount; u++) {
            if (bookings[u][t] > 0) {
                double cost = calculateCost(tripPrice[t], bookings[u][t]);
                cout << tripId[t] << "  " << tripName[t] << "  booked by "
                     << userName[u] << "  seats: " << bookings[u][t]
                     << "  amount: " << cost << endl;
                revenue += cost;
                any = true;
            }
        }
    }
    if (!any) cout << "No bookings on your trips yet." << endl;
    else cout << "Total revenue: " << revenue << endl;
}

// Displaying Seller menu 
void sellerMenu(int sellerIndex, string userId[], string userName[], int userCount,
                int tripId[], string tripName[], string tripDest[], double tripPrice[],
                int tripSeats[], string tripSeller[], int tripStatus[], int& tripCount,
                int bookings[][MAX_TRIPS]) {
    string sellerId = userId[sellerIndex];
    int choice;
    cout << "Welcome, " << userName[sellerIndex] << "!" << endl;
    do {
        cout << endl << "========== SELLER MENU ==========" << endl;
        cout << "1. Add trip" << endl;
        cout << "2. View my trips" << endl;
        cout << "3. Edit trip" << endl;
        cout << "4. Delete trip" << endl;
        cout << "5. View bookings" << endl;
        cout << "6. Logout" << endl;
        cout << "Enter your choice: ";
        choice = readInt();

        bool changed = false;
        switch (choice) {
            case 1:
                changed = addTrip(sellerId, tripId, tripName, tripDest, tripPrice,
                                  tripSeats, tripSeller, tripStatus, tripCount);
                break;
            case 2:
                viewMyTrips(sellerId, tripId, tripName, tripDest, tripPrice, tripSeats,
                            tripSeller, tripStatus, tripCount);
                break;
            case 3:
                changed = editTrip(sellerId, tripId, tripName, tripPrice, tripSeats,
                                   tripSeller, tripStatus, tripCount);
                break;
            case 4:
                changed = deleteTrip(sellerId, tripId, tripName, tripDest, tripPrice,
                                     tripSeats, tripSeller, tripStatus, tripCount,
                                     bookings, userCount);
                break;
            case 5:
                viewBookings(sellerId, userName, userCount, tripId, tripName, tripPrice,
                             tripSeller, tripCount, bookings);
                break;
            case 6:
                cout << "Logging out..." << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
        if (changed) {                                 // save only if something changed
            saveTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                      tripSeller, tripStatus, tripCount);
            saveBookings(bookings, userCount, tripCount);
        }
    } while (choice != 6);
}

void applyDiscount(double* price, double percent) {
    *price = *price - (*price * percent / 100);
}


double totalRevenue(int bookings[][MAX_TRIPS], double tripPrice[],
                    int userCount, int tripCount, int t) {
    if (t >= tripCount) return 0;                      // base case
    int seats = seatsBookedOnTrip(bookings, userCount - 1, t);
    return seats * tripPrice[t] + totalRevenue(bookings, tripPrice, userCount, tripCount, t + 1);
}

void viewAllUsers(string userId[], string userName[], char userRole[], int userCount) {
    cout << "======== ALL ACCOUNTS ========" << endl;
    for (int i = 0; i < userCount; i++) {
        string role = (userRole[i] == 'A') ? "Admin"
                    : (userRole[i] == 'S') ? "Seller" : "User";
        cout << i + 1 << ") " << userId[i] << "  -  " << userName[i]
             << "  -  " << role << endl;
    }
}

void viewAllTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
                  int tripSeats[], string tripSeller[], int tripStatus[], int tripCount) {
    cout << "======== ALL TRIPS ========" << endl;
    if (tripCount == 0) cout << "No trips in the system." << endl;
    for (int i = 0; i < tripCount; i++) {
        cout << tripId[i] << "  " << tripName[i] << "  (" << tripDest[i] << ")  "
             << tripPrice[i] << "  " << tripSeats[i] << " seats  seller: "
             << tripSeller[i] << "  status: ";
        switch (tripStatus[i]) {
            case PENDING:  cout << "Pending"  << endl; break;
            case APPROVED: cout << "Approved" << endl; break;
            case REJECTED: cout << "Rejected" << endl; break;
            default:       cout << "Unknown"  << endl;
        }
    }
}


bool reviewTrips(int tripId[], string tripName[], string tripSeller[], int tripStatus[],
                 int tripCount) {
    bool any = false;
    cout << "======== PENDING TRIPS ========" << endl;
    for (int i = 0; i < tripCount; i++) {
        if (tripStatus[i] == PENDING) {
            cout << tripId[i] << "  " << tripName[i] << "  seller: " << tripSeller[i] << endl;
            any = true;
        }
    }
    if (!any) {
        cout << "No pending trips." << endl;
        return false;
    }
    cout << "Enter the trip id to review (0 to cancel): ";
    int id = readInt();
    if (id == 0) return false;
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1 || tripStatus[idx] != PENDING) {
        cout << "Only pending trips can be reviewed." << endl;
        return false;
    }
    cout << "1. Approve" << endl << "2. Reject" << endl << "3. Cancel" << endl;
    cout << "Enter your decision: ";
    int decision = readInt();
    switch (decision) {
        case 1:
            tripStatus[idx] = APPROVED;
            cout << "Trip " << tripId[idx] << " approved." << endl;
            return true;
        case 2:
            tripStatus[idx] = REJECTED;
            cout << "Trip " << tripId[idx] << " rejected." << endl;
            return true;
        case 3:
            cout << "No change made." << endl;
            return false;
        default:
            cout << "Invalid decision." << endl;
            return false;
    }
}

void viewReports(char userRole[], int userCount, int tripSeats[], double tripPrice[],
                 int tripStatus[], int tripCount, int bookings[][MAX_TRIPS]) {
    int users = 0, sellers = 0, admins = 0;
    int pending = 0, approved = 0, rejected = 0;
    int seatsBooked = 0, seatsFree = 0;

    for (int i = 0; i < userCount; i++) {
        switch (userRole[i]) {
            case 'U': users++;   break;
            case 'S': sellers++; break;
            case 'A': admins++;  break;
        }
    }
    for (int t = 0; t < tripCount; t++) {
        switch (tripStatus[t]) {
            case PENDING:  pending++;  break;
            case APPROVED: approved++; break;
            case REJECTED: rejected++; break;
        }
        seatsFree += tripSeats[t];
        seatsBooked += seatsBookedOnTrip(bookings, userCount - 1, t);
    }
    cout << "======== REPORTS ========" << endl;
    cout << "Users: " << users << "   Sellers: " << sellers << "   Admins: " << admins << endl;
    cout << "Trips: " << tripCount << "  (Pending " << pending << ", Approved "
         << approved << ", Rejected " << rejected << ")" << endl;
    cout << "Seats booked: " << seatsBooked << "   Seats still free: " << seatsFree << endl;
    cout << "Total value of bookings: "
         << totalRevenue(bookings, tripPrice, userCount, tripCount, 0) << endl;
}


bool discountTrip(int tripId[], string tripName[], double tripPrice[], int tripCount) {
    cout << "Enter the trip id: ";
    int id = readInt();
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1) {
        cout << "Trip not found." << endl;
        return false;
    }
    cout << "Enter the discount percent (1 to 90): ";
    int percent = readInt();
    if (percent < 1 || percent > 90) {
        cout << "Discount must be between 1 and 90." << endl;
        return false;
    }
    applyDiscount(&tripPrice[idx], percent);
    cout << "New price of " << tripName[idx] << ": " << tripPrice[idx] << endl;
    return true;
}


bool deleteAnyTrip(int tripId[], string tripName[], string tripDest[], double tripPrice[],
                   int tripSeats[], string tripSeller[], int tripStatus[], int& tripCount,
                   int bookings[][MAX_TRIPS], int userCount) {
    cout << "Enter the trip id to delete: ";
    int id = readInt();
    int idx = binarySearchTrip(tripId, 0, tripCount - 1, id);
    if (idx == -1) {
        cout << "Trip not found." << endl;
        return false;
    }
    string answer;
    cout << "Delete " << tripName[idx] << "? (y/n): ";
    cin >> answer;
    if (answer == "y" || answer == "Y") {
        removeTripAt(idx, tripId, tripName, tripDest, tripPrice, tripSeats, tripSeller,
                     tripStatus, tripCount, bookings, userCount);
        cout << "Trip deleted." << endl;
        return true;
    }
    cout << "Nothing deleted." << endl;
    return false;
}


bool deleteAccount(string userId[], string userPass[], string userName[], char userRole[],
                   int& userCount, int tripId[], string tripName[], string tripDest[],
                   double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                   int& tripCount, int bookings[][MAX_TRIPS]) {
    cout << "Enter the id of the account to delete: ";
    string id;
    cin >> id;
    int idx = -1;
    for (int i = 0; i < userCount; i++) {
        if (userId[i] == id) idx = i;
    }
    if (idx == -1) {
        cout << "Account not found." << endl;
        return false;
    }
    if (userRole[idx] == 'A') {
        cout << "An admin account cannot be deleted." << endl;
        return false;
    }
    if (userRole[idx] == 'U') {
        for (int t = 0; t < tripCount; t++) {          // return the user's seats
            tripSeats[t] += bookings[idx][t];
        }
    } else {
        // seller: remove all their trips (backward loop keeps shifting safe)
        for (int t = tripCount - 1; t >= 0; t--) {
            if (tripSeller[t] == id) {
                removeTripAt(t, tripId, tripName, tripDest, tripPrice, tripSeats,
                             tripSeller, tripStatus, tripCount, bookings, userCount);
            }
        }
    }
    for (int i = idx; i < userCount - 1; i++) {        // shift users and grid rows up
        userId[i]   = userId[i + 1];
        userPass[i] = userPass[i + 1];
        userName[i] = userName[i + 1];
        userRole[i] = userRole[i + 1];
        for (int t = 0; t < tripCount; t++) {
            bookings[i][t] = bookings[i + 1][t];
        }
    }
    for (int t = 0; t < MAX_TRIPS; t++) {
        bookings[userCount - 1][t] = 0;                // clear old last row
    }
    userCount--;
    cout << "Account " << id << " deleted." << endl;
    return true;
}

void adminMenu(int adminIndex, string userId[], string userPass[], string userName[],
               char userRole[], int& userCount, int tripId[], string tripName[],
               string tripDest[], double tripPrice[], int tripSeats[], string tripSeller[],
               int tripStatus[], int& tripCount, int bookings[][MAX_TRIPS]) {
    int choice;
    cout << "Welcome, " << userName[adminIndex] << "!" << endl;
    do {
        cout << endl << "========== ADMIN MENU ==========" << endl;
        cout << "1. View all accounts" << endl;
        cout << "2. View all trips" << endl;
        cout << "3. Review pending trips" << endl;
        cout << "4. View reports" << endl;
        cout << "5. Discount a trip" << endl;
        cout << "6. Delete any trip" << endl;
        cout << "7. Delete an account" << endl;
        cout << "8. Logout" << endl;
        cout << "Enter your choice: ";
        choice = readInt();

        bool tripsChanged = false;
        switch (choice) {
            case 1:
                viewAllUsers(userId, userName, userRole, userCount);
                break;
            case 2:
                viewAllTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                             tripSeller, tripStatus, tripCount);
                break;
            case 3:
                tripsChanged = reviewTrips(tripId, tripName, tripSeller, tripStatus, tripCount);
                break;
            case 4:
                viewReports(userRole, userCount, tripSeats, tripPrice, tripStatus,
                            tripCount, bookings);
                break;
            case 5:
                tripsChanged = discountTrip(tripId, tripName, tripPrice, tripCount);
                break;
            case 6:
                tripsChanged = deleteAnyTrip(tripId, tripName, tripDest, tripPrice, tripSeats,
                                             tripSeller, tripStatus, tripCount, bookings,
                                             userCount);
                break;
            case 7:
                if (deleteAccount(userId, userPass, userName, userRole, userCount, tripId,
                                  tripName, tripDest, tripPrice, tripSeats, tripSeller,
                                  tripStatus, tripCount, bookings)) 
                {
                    saveUsers(userId, userPass, userName, userRole, userCount);
                    tripsChanged = true;
                }
                break;
            case 8:
                cout << "Logging out..." << endl;
                break;
            default:
                cout << "Invalid choice." << endl;
        }
        if (tripsChanged) {                            // save only if something changed
            saveTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                      tripSeller, tripStatus, tripCount);
            saveBookings(bookings, userCount, tripCount);
        }
    } while (choice != 8);
}
