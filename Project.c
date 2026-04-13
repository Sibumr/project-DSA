#include <stdio.h>
#include <stdlib.h>
#include <string.h>
struct Passenger {
    int id;
    char name[50];
    int age;
    struct Passenger* next;
};

struct Train {
    int trainNo;
    char trainName[50];
    int totalSeats;
    int availableSeats;
    struct Passenger* passengerList;
};
void menu() {
    printf("\n1. Add Train");
    printf("\n2. View Trains");
    printf("\n3. Book Ticket");
    printf("\n4. Cancel Ticket");
    printf("\n5. View Passengers");
    printf("\n6. Exit");
}
void addTrain(struct Train trains[], int *count) {
    printf("Enter Train No: ");
    scanf("%d", &trains[*count].trainNo);

    printf("Enter Train Name: ");
    scanf("%s", trains[*count].trainName);

    printf("Enter Total Seats: ");
    scanf("%d", &trains[*count].totalSeats);

    trains[*count].availableSeats = trains[*count].totalSeats;
    trains[*count].passengerList = NULL;

    (*count)++;
}
void displayTrains(struct Train trains[], int count) {
    for(int i = 0; i < count; i++) {
        printf("\nTrain No: %d", trains[i].trainNo);
        printf("\nName: %s", trains[i].trainName);
        printf("\nAvailable Seats: %d\n", trains[i].availableSeats);
    }
}
void bookTicket(struct Train trains[], int count) {
    int trainNo;
    printf("Enter Train No: ");
    scanf("%d", &trainNo);

    for(int i = 0; i < count; i++) {
        if(trains[i].trainNo == trainNo) {

            if(trains[i].availableSeats <= 0) {
                printf("No seats available\n");
                return;
            }

            struct Passenger* newP = (struct Passenger*)malloc(sizeof(struct Passenger));

            printf("Enter ID: ");
            scanf("%d", &newP->id);
            printf("Enter Name: ");
            scanf("%s", newP->name);
            printf("Enter Age: ");
            scanf("%d", &newP->age);

            newP->next = trains[i].passengerList;
            trains[i].passengerList = newP;

            trains[i].availableSeats--;

            printf("Ticket Booked!\n");
            return;
        }
    }
    printf("Train not found\n");
}
void cancelTicket(struct Train trains[], int count) {
    int trainNo, id;
    printf("Enter Train No: ");
    scanf("%d", &trainNo);

    printf("Enter Passenger ID: ");
    scanf("%d", &id);

    for(int i = 0; i < count; i++) {
        if(trains[i].trainNo == trainNo) {

            struct Passenger *temp = trains[i].passengerList, *prev = NULL;

            while(temp != NULL) {
                if(temp->id == id) {
                    if(prev == NULL)
                        trains[i].passengerList = temp->next;
                    else
                        prev->next = temp->next;

                    free(temp);
                    trains[i].availableSeats++;

                    printf("Ticket Cancelled\n");
                    return;
                }
                prev = temp;
                temp = temp->next;
            }
        }
    }
    printf("Passenger not found\n");
}
void viewPassengers(struct Train trains[], int count) {
    int trainNo;
    printf("Enter Train No: ");
    scanf("%d", &trainNo);

    for(int i = 0; i < count; i++) {
        if(trains[i].trainNo == trainNo) {

            struct Passenger* temp = trains[i].passengerList;

            while(temp != NULL) {
                printf("\nID: %d Name: %s Age: %d",
                       temp->id, temp->name, temp->age);
                temp = temp->next;
            }
            return;
        }
    }
}
int main() {
    struct Train trains[10];
    int count = 0, choice;

    while(1) {
        menu();
        printf("\nEnter choice: ");
        scanf("%d", &choice);

        switch(choice) {
            case 1: addTrain(trains, &count); break;
            case 2: displayTrains(trains, count); break;
            case 3: bookTicket(trains, count); break;
            case 4: cancelTicket(trains, count); break;
            case 5: viewPassengers(trains, count); break;
            case 6: return 0;
            default: printf("Invalid choice\n");
        }
    }
}