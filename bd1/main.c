/* APL121 Бие даалт №1 - Code Quest
   Сэдэв 27: Зогсоолын төлбөр
   Орсон, гарсан цаг -> зогссон минут -> төлбөр. Эхний 30 минут үнэгүй. */

#include <stdio.h>

#define FREE_MIN 30      /* үнэгүй минут */
#define FEE_1     1500   /* төлөх минут <= 60  */
#define FEE_2     3500   /* төлөх минут <= 180 */
#define FEE_3     6000   /* төлөх минут <= 360 */
#define FEE_MAX   9000   /* 360-аас дээш (өдрийн дээд) */

int main(void)
{
    int n, i;
    int plate, inH, inM, outH, outM;
    int minutes, billable, fee, ok;
    int totalFee = 0;
    int longestMin = 0, longestPlate = 0;   /* хамгийн удаан зогссон машин */

    printf("=== PARKING FEE CALCULATOR ===\n");

    /* 7. Оролтын шалгалт: машины тоо 5-10 байх ёстой */
    do {
        printf("How many cars today (5-10): ");
        scanf("%d", &n);
        if (n < 5 || n > 10) {
            printf("Error! Enter a number from 5 to 10.\n");
        }
    } while (n < 5 || n > 10);

    /* Хүснэгтийн толгой (баганууд тэгшрэнэ) */
    printf("\n%-4s %-8s %-8s %-8s %8s %10s\n",
           "No", "Plate", "In", "Out", "Minutes", "Fee(MNT)");
    printf("---------------------------------------------------\n");

    /* 4. Давталт: машин бүрийн өгөгдөл авч, мөр хэвлэнэ */
    for (i = 1; i <= n; i++) {

        printf("\n--- Car %d ---\n", i);

        /* 7. Улсын дугаар: 4 оронтой тоо */
        do {
            printf("Plate number (1000-9999): ");
            scanf("%d", &plate);
            if (plate < 1000 || plate > 9999) {
                printf("Error! Plate must be 4 digits.\n");
            }
        } while (plate < 1000 || plate > 9999);

        /* 7. Цагийн шалгалт: хүрээ + гарсан цаг орсноос хойш */
        do {
            printf("Entry time (hour minute): ");
            scanf("%d %d", &inH, &inM);
            printf("Exit time  (hour minute): ");
            scanf("%d %d", &outH, &outM);

            minutes = (outH * 60 + outM) - (inH * 60 + inM);   /* 2. арифметик */

            /* 2. логик: && ба || */
            ok = (inH >= 0 && inH <= 23) && (outH >= 0 && outH <= 23)
              && (inM >= 0 && inM <= 59) && (outM >= 0 && outM <= 59);

            if (ok == 0 || minutes <= 0) {
                printf("Error! Hours 0-23, minutes 0-59, exit must be after entry.\n");
            }
        } while (ok == 0 || minutes <= 0);

        /* 5. Дэд алгоритм (Flowgorithm-д функц, энд main дотор) */
        /* 3. else-if шат: төлбөр бодох */
        if (minutes <= FREE_MIN) {
            fee = 0;
        } else {
            billable = minutes - FREE_MIN;
            if (billable <= 60) {
                fee = FEE_1;
            } else if (billable <= 180) {
                fee = FEE_2;
            } else if (billable <= 360) {
                fee = FEE_3;
            } else {
                fee = FEE_MAX;
            }
        }

        totalFee = totalFee + fee;

        /* 6. Хайлт: хамгийн удаан зогссон машин */
        if (minutes > longestMin) {
            longestMin = minutes;
            longestPlate = plate;
        }

        /* Хүснэгтийн мөр */
        printf("%-4d %-8d %02d:%02d    %02d:%02d    %8d %10d\n",
               i, plate, inH, inM, outH, outM, minutes, fee);
    }

    printf("---------------------------------------------------\n");
    printf("Total income: %d MNT\n", totalFee);
    printf("Longest parked: plate %d, %d minutes (%d h %d min)\n",
           longestPlate, longestMin, longestMin / 60, longestMin % 60);

    return 0;
}



