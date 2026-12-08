#include <stdio.h>
#include <string.h>

#define MAX_CARS 100
#define RATE 1000   // fee per hour in tugrik (change to your bd1 rate if you want)
#define FILE_NAME "bd2/data/cars.txt"

struct Car {
    char plate[20];
    int inHour;
    int outHour;
    int fee;
    int parked;   // 1 = in the lot, 0 = left
};

void clearInput(void);
int readInt(void);
void showMenu(void);
int findCar(struct Car cars[], int count, const char plate[]);
void addCar(struct Car cars[], int *count);
void exitCar(struct Car cars[], int count);
void searchCar(struct Car cars[], int count);
void showAll(struct Car cars[], int count);
void saveFile(struct Car cars[], int count);
int loadFile(struct Car cars[]);
void sortByFee(struct Car cars[], int count);
int totalIncome(struct Car cars[], int n);

int main(void) {
    struct Car cars[MAX_CARS];
    int count = loadFile(cars);
    int choice;

    do {
        showMenu();
        choice = readInt();
        switch (choice) {
            case 1: addCar(cars, &count); break;
            case 2: exitCar(cars, count); break;
            case 3: searchCar(cars, count); break;
            case 4: showAll(cars, count); break;
            case 5: sortByFee(cars, count); showAll(cars, count); break;
            case 6: printf("Total income: %d\n", totalIncome(cars, count)); break;
            case 0: printf("Goodbye!\n"); break;
            default: printf("Invalid choice, try again.\n");
        }
    } while (choice != 0);
    saveFile(cars, count);
    return 0;
}

// throw away everything left on the input line
void clearInput(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

// read an integer safely, return -1 if the user typed something else
int readInt(void) {
    int value;
    int ok = scanf("%d", &value);
    clearInput();
    if (ok != 1) {
        return -1;
    }
    return value;
}

void showMenu(void) {
    printf("\n=== PARKING SYSTEM ===\n");
    printf("1. Add car (entry)\n");
    printf("2. Car exit (calculate fee)\n");
    printf("3. Search car by plate\n");
    printf("4. Show all cars\n");
    printf("5. Sort by fee (high to low)\n");
    printf("6. Total income\n");
    printf("0. Exit\n");
    printf("Choose: ");
}

// returns the index of the latest record with this plate, or -1
int findCar(struct Car cars[], int count, const char plate[]) {
    for (int i = count - 1; i >= 0; i--) {
        if (strcmp(cars[i].plate, plate) == 0) {
            return i;
        }
    }
    return -1;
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
    clearInput();
    if (strlen(plate) < 3) {
        printf("Plate is too short.\n");
        return;
    }
    int idx = findCar(cars, *count, plate);
    if (idx != -1 && cars[idx].parked) {
        printf("This car is already in the lot.\n");
        return;
    }
    printf("Entry hour (0-23): ");
    hour = readInt();
    if (hour < 0 || hour > 23) {
        printf("Invalid hour.\n");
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

void exitCar(struct Car cars[], int count) {
    char plate[20];
    int hour;

    printf("Plate number: ");
    scanf("%19s", plate);
    clearInput();
    int idx = findCar(cars, count, plate);
    if (idx == -1) {
        printf("Car not found.\n");
        return;
    }
    if (!cars[idx].parked) {
        printf("This car has already left.\n");
        return;
    }
    printf("Exit hour (0-23): ");
    hour = readInt();
    if (hour < 0 || hour > 23 || hour < cars[idx].inHour) {
        printf("Invalid hour (must be %d-23).\n", cars[idx].inHour);
        return;
    }
    int hours = hour - cars[idx].inHour;
    if (hours == 0) {
        hours = 1;   // minimum 1 hour
    }
    cars[idx].outHour = hour;
    cars[idx].fee = hours * RATE;
    cars[idx].parked = 0;
    printf("Car %s stayed %d hour(s). Fee: %d\n", cars[idx].plate, hours, cars[idx].fee);
}

void searchCar(struct Car cars[], int count) {
    char plate[20];

    printf("Plate number: ");
    scanf("%19s", plate);
    clearInput();
    int idx = findCar(cars, count, plate);
    if (idx == -1) {
        printf("Car not found.\n");
        return;
    }
    if (cars[idx].parked) {
        printf("%s | in: %d:00 | still parked\n", cars[idx].plate, cars[idx].inHour);
    } else {
        printf("%s | in: %d:00 | out: %d:00 | fee: %d\n", cars[idx].plate,
               cars[idx].inHour, cars[idx].outHour, cars[idx].fee);
    }
}

void showAll(struct Car cars[], int count) {
    if (count == 0) {
        printf("No cars yet.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        printf("%d. %s | in: %d:00 | ", i + 1, cars[i].plate, cars[i].inHour);
        if (cars[i].parked) {
            printf("parked\n");
        } else {
            printf("left at %d:00 | fee: %d\n", cars[i].outHour, cars[i].fee);
        }
    }
}

// write every car as one line of text
void saveFile(struct Car cars[], int count) {
    FILE *fp = fopen(FILE_NAME, "w");
    if (fp == NULL) {
        printf("Could not save the file.\n");
        return;
    }
    for (int i = 0; i < count; i++) {
        fprintf(fp, "%s %d %d %d %d\n", cars[i].plate, cars[i].inHour,
                cars[i].outHour, cars[i].fee, cars[i].parked);
    }
    fclose(fp);
}

// read the cars back, returns how many were loaded
int loadFile(struct Car cars[]) {
    FILE *fp = fopen(FILE_NAME, "r");
    int count = 0;

    if (fp == NULL) {
        return 0;   // no file yet, start empty
    }
    while (count < MAX_CARS &&
           fscanf(fp, "%19s %d %d %d %d", cars[count].plate,
                  &cars[count].inHour, &cars[count].outHour,
                  &cars[count].fee, &cars[count].parked) == 5) {
        count++;
    }
    fclose(fp);
    return count;
}

// bubble sort: highest fee first
void sortByFee(struct Car cars[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = 0; j < count - 1 - i; j++) {
            if (cars[j].fee < cars[j + 1].fee) {
                struct Car temp = cars[j];
                cars[j] = cars[j + 1];
                cars[j + 1] = temp;
            }
        }
    }
}

// recursion: sum of the fees of the first n cars
int totalIncome(struct Car cars[], int n) {
    if (n == 0) {
        return 0;   // base case: no cars, no income
    }
    return cars[n - 1].fee + totalIncome(cars, n - 1);   // last car + the rest
}