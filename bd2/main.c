#include <stdio.h>
#include <string.h>

#define MAX_CARS 100

struct Car {
    char plate[20];   // plate number, e.g. 1234УБА
    int inHour;       // hour the car entered (0-23)
    int outHour;      // hour the car left (0-23)
    int fee;          // fee to pay
    int parked;       // 1 = still in the lot, 0 = already left
};

void showMenu(void);
void addCar(struct Car cars[], int *count);
void showAll(struct Car cars[], int count);

int main(void) {
    struct Car cars[MAX_CARS];
    int count = 0;
    int choice;

    do {
        showMenu();
        if (scanf("%d", &choice) != 1) {
            int c;
            while ((c = getchar()) != '\n' && c != EOF);
            choice = -1;
        }
        switch (choice) {
            case 1: addCar(cars, &count); break;
            case 2: showAll(cars, count); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);

    return 0;
}

void showMenu(void) {
    printf("\n=== PARKING SYSTEM ===\n");
    printf("1. Add car\n");
    printf("2. Show all cars\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

void addCar(struct Car cars[], int *count) {
    char plate[20];
    int hour;

    if (*count >= MAX_CARS) {
        printf("Parking is full!\n");
        return;
    }
    printf("Plate number: ");
    scanf("%19s", plate);
    if (strlen(plate) < 3) {
        printf("Plate is too short.\n");
        return;
    }
    printf("Entry hour (0-23): ");
    if (scanf("%d", &hour) != 1 || hour < 0 || hour > 23) {
        printf("Invalid hour.\n");
        int c;
        while ((c = getchar()) != '\n' && c != EOF);
        return;
    }
    strcpy(cars[*count].plate, plate);
    cars[*count].inHour = hour;
    cars[*count].outHour = 0;
    cars[*count].fee = 0;
    cars[*count].parked = 1;
    (*count)++;
    printf("Car added.\n");
}

void showAll(struct Car cars[], int count) {
    if (count == 0) {
        printf("No cars yet.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d. %s | in: %d:00 | %s\n", i + 1, cars[i].plate,
               cars[i].inHour, cars[i].parked ? "parked" : "left");
    }
}