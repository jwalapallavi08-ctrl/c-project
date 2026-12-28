#include <stdio.h>
#include <string.h>
#define TOTAL_SEATS 20
struct Seat{
    int seatNo;
    char passengerName[40];
    int age;
    int isBooked;
};
int main(){
    struct Seat seats[TOTAL_SEATS];
    int i, choice, seatNo, found, booked;
    char name[40];
    /* Initialize all seats */
    for (i = 0; i < TOTAL_SEATS; i++){
        seats[i].seatNo = i + 1;
        seats[i].passengerName[0] = '\0';
        seats[i].age = 0;
        seats[i].isBooked = 0;
    }
    do
    {
        printf("\n===== BUS / TRAIN SEAT RESERVATION SYSTEM =====\n");
        printf("1. Display Seat Map and Occupancy\n");
        printf("2. Book a Seat\n");
        printf("3. Book First Available Seat\n");
        printf("4. Cancel Booking\n");
        printf("5. Search Passenger\n");
        printf("6. Display All Bookings\n");
        printf("0. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice){
            case 1:
                booked = 0;

                printf("\nSeat Map (B = Booked, A = Available)\n");
                for (i = 0; i < TOTAL_SEATS; i++){
                    if (seats[i].isBooked == 1){
                        printf("[%02d:B] ", seats[i].seatNo);
                        booked++;
                    }
                    else{
                        printf("[%02d:A] ", seats[i].seatNo);
                    }
                    if ((i + 1) % 4 == 0){
                        printf("\n");
                    }
                }
                printf("\nTotal Seats: %d\n", TOTAL_SEATS);
                printf("Booked Seats: %d\n", booked);
                printf("Available Seats: %d\n", TOTAL_SEATS - booked);
                printf("Occupancy: %.2f%%\n",
                       (booked * 100.0) / TOTAL_SEATS);
                break;
            case 2:
                printf("Enter seat number (1-20): ");
                scanf("%d", &seatNo);
                if (seatNo < 1 || seatNo > TOTAL_SEATS){
                    printf("Invalid seat number.\n");
                }
                else if (seats[seatNo - 1].isBooked == 1){
                    printf("This seat is already booked.\n");
                }
                else{
                    printf("Enter passenger name (one word): ");
                    scanf("%39s", name);
                    printf("Enter passenger age: ");
                    scanf("%d", &seats[seatNo - 1].age);
                    strcpy(seats[seatNo - 1].passengerName, name);
                    seats[seatNo - 1].isBooked = 1;
                    printf("Seat booked successfully!\n");
                }
                break;
            case 3:
                found = 0;
                for (i = 0; i < TOTAL_SEATS; i++){
                    if (seats[i].isBooked == 0){
                        printf("Enter passenger name (one word): ");
                        scanf("%39s", name);
                        printf("Enter passenger age: ");
                        scanf("%d", &seats[i].age);
                        strcpy(seats[i].passengerName, name);
                        seats[i].isBooked = 1;
                        printf("Seat %d booked successfully!\n",
                               seats[i].seatNo);
                        found = 1;
                        break;
                    }
                }
                if (found == 0){
                    printf("No seats are available.\n");
                }
                break;
            case 4:
                printf("Enter seat number to cancel (1-20): ");
                scanf("%d", &seatNo);
                if (seatNo < 1 || seatNo > TOTAL_SEATS){
                    printf("Invalid seat number.\n");
                }
                else if (seats[seatNo - 1].isBooked == 0){
                    printf("This seat is already available.\n");
                }
                else{
                    seats[seatNo - 1].isBooked = 0;
                    seats[seatNo - 1].passengerName[0] = '\0';
                    seats[seatNo - 1].age = 0;
                    printf("Booking cancelled successfully.\n");
                }
                break;
            case 5:
                printf("Enter passenger name to search: ");
                scanf("%39s", name);
                found = 0;
                for (i = 0; i < TOTAL_SEATS; i++){
                    if (seats[i].isBooked == 1 && strcmp(seats[i].passengerName, name) == 0){
                        printf("Passenger Found!\n");
                        printf("Seat Number: %d\n", seats[i].seatNo);
                        printf("Name: %s\n", seats[i].passengerName);
                        printf("Age: %d\n", seats[i].age);
                        found = 1;
                    }
                }
                if (found == 0){
                    printf("Passenger not found.\n");
                }
                break;
            case 6:
                found = 0;
                printf("\n===== BOOKED PASSENGERS =====\n");
                for (i = 0; i < TOTAL_SEATS; i++){
                    if (seats[i].isBooked == 1){
                        printf("Seat: %d  Name: %s  Age: %d\n",
                               seats[i].seatNo,
                               seats[i].passengerName,
                               seats[i].age);
                        found = 1;
                    }
                }
                if (found == 0){
                    printf("No bookings available.\n");
                }
                break;
            case 0:
                printf("Thank you!\n");
                break;
            default:
                printf("Invalid choice. Try again.\n");
        }
    } while (choice != 0);
    return 0;
}