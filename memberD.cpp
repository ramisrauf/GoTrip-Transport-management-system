// ternary operator is used to pick the role name.
void viewAllUsers(string userId[], string userName[], char userRole[], int userCount) {
    cout<<"======== ALL ACCOUNTS ========"<<endl;
    for(int i=0; i<userCount; i++) {
        string role = (userRole[i] == 'A') ? "Admin"
                    : (userRole[i] == 'S') ? "Seller" : "User";
        cout << i + 1 << ") " << userId[i] << "  -  " << userName[i]
             << "  -  " << role << endl;
    }
}

//function for viewing trips 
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

//function for reviewing trips that uses binary search to find the trip ID and then allows the admin to approve or reject it.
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