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
