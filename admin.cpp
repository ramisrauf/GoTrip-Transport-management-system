#include<iostream>

using namespace std;

//global variables
const int pending=0;
const int approved=1;
const int rejected=2;
const int Max_trips=5;
const int max_Users=5;
const int user=1;
const int seller=2;
const int admin=3;


//function 1: finds the index of a trip ID in the array without making any changes to the array
int find_TripIndex(const int trip_IDs[],int size, int target_ID ){
    for(int i=0;i<size;i++){
        if(trip_IDs[i]==target_ID) return i;
    }
    return -1; // Return -1 if the trip ID is not found
}

//function 2: approves a trip request but calling the find_TripIndex function to find the index of the trip ID in the array and then changing the status of that trip ID to approved
void approve_Trips(int trip_IDs[],int trip_Status[],int size,int target_ID){
    int index=find_TripIndex( trip_IDs, size, target_ID);
    if(index!=-1){
        if(trip_Status[index]==pending){
            trip_Status[index]=approved;
            cout<<"Trip ID "<<trip_IDs[index]<<" has been approved."<<endl;
            cout<<endl;
        }else {
            cout<<"Only pending trip requests can be approved."<<endl;
            cout<<endl;
        }
    }else{
        cout<<"Trip ID "<<target_ID<<" not found."<<endl;
        cout<<endl;
    }

    
}

//function 3: rejects a trip request by calling the find_TripIndex function to find the index of the trip ID in the array and then changing the status of that trip ID to rejected
void reject_Trips(int trip_IDs[], int trip_Status[], int size, int target_ID){
    int index=find_TripIndex(trip_IDs, size, target_ID);
    if(index!=-1){
        if(trip_Status[index]==pending){
            trip_Status[index]=rejected;
            cout<<"Trip ID "<<trip_IDs[index]<<" has been rejected."<<endl;
            cout<<endl;
        }else {
            cout<<"Only pending trip requests can be rejected."<<endl;
            cout<<endl;
        }
    }else{
        cout<<"Trip ID "<<target_ID<<" not found."<<endl;
        cout<<endl;
    }
}

//function 4: displays the status of a trip request by calling the find_TripIndex function to find the index of the trip ID in the array and then displaying the status of that trip ID
void status_Trips(const int trip_IDs[], const int trip_Status[], int size, int target_ID){
    int index=find_TripIndex(trip_IDs, size, target_ID);
    if(index!=-1){
        if(trip_Status[index]==pending){
            cout<<"Trip ID "<<trip_IDs[index]<<" is Pending."<<endl;
            cout<<endl;
        }else if(trip_Status[index]==approved){
            cout<<"Trip ID "<<trip_IDs[index]<<" is Approved."<<endl;
            cout<<endl;
        }else{
            cout<<"Trip ID "<<trip_IDs[index]<<" is Rejected."<<endl;
            cout<<endl;     
        }
    }else{
        cout<<"Trip ID "<<target_ID<<" not found."<<endl;
        cout<<endl;
    }
}

//function 5: displays the pending trips
void pending_Trips(const int trip_IDs[],const int trip_Status[],int size){
    bool hasPending=false;
    cout<<"Pending Trips:"<<endl;
    for(int i=0;i<size;i++){
        if(trip_Status[i]==pending){
            cout<<trip_IDs[i]<<endl;
            hasPending=true;
        }
    }
    cout<<endl;
    if(!hasPending){
        cout<<"No pending trips."<<endl;
        cout<<endl;
    }
}

int main(){
    
    int trip_IDs[Max_trips]={101,102,103,104,105};
    int trip_Status[Max_trips]={pending,pending,pending,pending,pending};
    string user_IDs[max_Users]={"user1","user2","user3","user4","user5"};
    string user_Names[max_Users]={"ali","sarah","Ahmed","ayesha","alishba"};
    int user_Roles[max_Users]={1,1,2,2,3};
    string trip_Names[Max_trips]={"trip1","trip2","trip3","trip4","trip5"};
    string trip_Sellers[Max_trips]={"seller1","seller2","seller3","seller4","seller5"};
    int target_ID;
    int choice;

    for(int i=0;i<Max_trips;i++){
        cout<<trip_IDs[i];
        if(trip_Status[i]==pending){
            cout<<" : Pending"<<endl;   
        }else if(trip_Status[i]==approved){
            cout<<" : Approved"<<endl;
            
        }else{
            cout<<" : Rejected"<<endl;
            
        }
    }
    cout<<endl;

    do{cout<<"~~~~~~~~~~WELCOME TO THE ADMIN PANEL~~~~~~~~~~"<<endl;
    cout<<"1. Approve Trip Request"<<endl;
    cout<<"2. Reject Trip Request"<<endl;
    cout<<"3. Status of Trip Request"<<endl;
    cout<<"4. View pending trips"<<endl;
    cout<<"5. Exit"<<endl;
    cout<<endl;
    cout<<"Enter your choice: ";
    cin>>choice;


    switch(choice){
        case 1: 
            cout<<"Enter the trip ID to approve: ";
            cin>>target_ID;
            approve_Trips(trip_IDs, trip_Status, Max_trips, target_ID);
            break;
            
        case 2:
            cout<<"Enter the trip ID to reject: ";
            cin>>target_ID;
            reject_Trips(trip_IDs, trip_Status, Max_trips, target_ID);
            break;
        case 3:
            cout<<"Enter the trip ID to check status: ";
            cin>>target_ID;
            status_Trips(trip_IDs, trip_Status, Max_trips, target_ID);
            break;

        case 4:
            pending_Trips(trip_IDs, trip_Status, Max_trips);
            break;
        case 5:
            cout<<"Exiting the program."<<endl;
            break;
        default:
            cout<<"Invalid choice. Please try again."<<endl;
            break;
    }
   }while(choice!=5);
    

       return 0; 
    }
