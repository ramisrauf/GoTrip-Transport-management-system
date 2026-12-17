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
        bookings[u][tripCount - 1] = 0;                // clear old last column
    }
    tripCount--;
}

// Member D - Week 4: recursive, seats booked on one trip by users 0..u.
int seatsBookedOnTrip(int bookings[][MAX_TRIPS], int u, int tripIndex) {
    if (u < 0) return 0;                               // base case
    return bookings[u][tripIndex] + seatsBookedOnTrip(bookings, u - 1, tripIndex);
}

// Member C - Week 1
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

// Member C - Week 1 (readInt added in Week 2)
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

// Member C - Week 2, switched to pointer