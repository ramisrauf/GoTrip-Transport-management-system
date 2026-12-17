string toLowerCase(string word) {
    for (int i = 0; i < (int)word.length(); i++) {
        if (word[i] >= 'A' && word[i] <= 'Z') word[i] = word[i] + 32;
    }
    return word;
}
//creating menu for user
void viewTrips(int tripId[], string tripName[], string tripDest[], double tripPrice[],
  int tripSeats[], string tripSeller[], int tripStatus[], int tripCount) {
    bool any = false;
    //displaying the trips.
     cout << "======== AVAILABLE TRIPS ========" << endl;
    for (int i = 0; i < tripCount; i++) {
        if (tripStatus[i] == APPROVED) {
           cout << "Trip id:     " << tripId[i] << endl;
            cout << "Name:        " << tripName[i] << endl;
            cout << "Destination: " << tripDest[i] << endl;
            cout << "Price:       " << tripPrice[i] << endl;
           cout << "Seats left:  " << tripSeats[i] << endl;
            cout << "Seller:      " << tripSeller[i] << endl;
            any = true;
        }
    }
    if (!any) cout << "No trips available." << endl;
}
// searching trips by destination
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
    }//treating edge case
    if (!any) cout << "No trips available for " << dest << "." << endl;
}

