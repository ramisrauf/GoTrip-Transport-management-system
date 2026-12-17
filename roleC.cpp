
// trip arrays and every column of the bookings grid one step left.
void removeTripAt(int index, int tripId[], string tripName[], string tripDest[],
                  double tripPrice[], int tripSeats[], string tripSeller[], int tripStatus[],
                  int& tripCount, int bookings[][MAX_TRIPS], int userCount) {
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
        bookings[u][tripCount - 1] = 0;            }
    tripCount--;
}


int seatsBookedOnTrip(int bookings[][MAX_TRIPS], int u, int tripIndex) {
    if (u < 0) return 0;                               // base case
    return bookings[u][tripIndex] + seatsBookedOnTrip(bookings, u - 1, tripIndex);
}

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
    else newId = tripId[tripCount - 1] + 1;           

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
    double* pricePtr = &tripPrice[idx];              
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
    tripStatus[idx] = PENDING;                         
    cout << "Trip " << tripName[idx] << " updated. Status is now Pending." << endl;
    return true;
}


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
        if (changed) {                                
            saveTrips(tripId, tripName, tripDest, tripPrice, tripSeats,
                      tripSeller, tripStatus, tripCount);
            saveBookings(bookings, userCount, tripCount);
        }
    } while (choice != 6);
}
