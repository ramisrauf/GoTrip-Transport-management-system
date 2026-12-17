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
              string tripDest[], double tripPrice[], int tripSeats[], string tripSeller[],
              int tripStatus[], int& tripCount, int bookings[][MAX_TRIPS]);
