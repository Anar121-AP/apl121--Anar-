# Parking System (APL121 Бие даалт №2 - Мини төсөл)

## Topic
Continuation of Бие даалт №1, topic 27 "Зогсоолын төлбөр" (parking fee).
In bd1 I calculated one parking fee. In bd2 it became a full console program
that stores many cars, searches, sorts, calculates income and saves everything to a file.

## What I added compared to bd1
- struct Car and an array of cars instead of single variables
- functions with prototypes instead of everything in main
- search by plate number and sort by fee
- a recursive function for the total income
- saving to and loading from a file (data survives closing the program)
- input checks so wrong input does not crash the program

## Problem it solves
A parking lot needs to record cars when they enter and leave, calculate the fee,
find a car by its plate number, see the biggest fees, and keep the data after
the program is closed.

## How to run
From the repository folder:

    gcc bd2/main.c -o bd2/parking
    ./bd2/parking          (Windows: .\bd2\parking.exe)

The program reads and writes bd2/data/cars.txt, so run it from the repository folder.
Rate: 1000 per hour, minimum 1 hour.

## Menu
1. Add car (entry)
2. Car exit (calculate fee)
3. Search car by plate
4. Show all cars
5. Sort by fee (high to low)
6. Total income
0. Exit (saves the data)

## Sample output

    Choose: 1
    Plate number: СЁО1231
    Entry hour (0-23): 8
    Car added.

    Choose: 2
    Plate number: СЁО1231
    Exit hour (0-23): 10
    Car СЁО1231 stayed 2 hour(s). Fee: 2000

    Choose: 5
    1. 1234УБА | in: 9:00 | left at 12:00 | fee: 3000
    2. СЁО1231 | in: 8:00 | left at 10:00 | fee: 2000
    3. 5678УНА | in: 10:00 | parked

    Choose: 6
    Total income: 5000

## Requirements and functions

| # | Requirement | Where in main.c |
|---|-------------|-----------------|
| 1 | struct and array of structs | struct Car, array cars[MAX_CARS] in main |
| 2 | 5+ functions with prototypes, main under 40 lines | addCar, exitCar, searchCar, showAll, findCar, sortByFee, totalIncome, saveFile, loadFile, showMenu, readInt, clearInput; main is under 40 lines |
| 3 | switch + loop menu with Exit | main: do-while loop with switch (choice), case 0 exits |
| 4 | 2+ string.h functions | strcmp in findCar, strcpy and strlen in addCar |
| 5 | Search and sort | findCar (used by searchCar, exitCar), sortByFee (bubble sort by fee) |
| 6 | Recursive function | totalIncome |
| 7 | Pointer / array changed inside a function | addCar(cars, &count) changes count; exitCar and sortByFee change the cars array |
| 8 | File: load at start, save at exit | loadFile (fopen, fscanf), saveFile (fopen, fprintf), called in main |
| 9 | Wrong input does not crash | readInt and clearInput, checks in addCar and exitCar |

## Files
- main.c - the program
- design.fprg, design.png - Flowgorithm chart of the main menu loop
- design_findCar.png - Flowgorithm chart of the search function findCar
- tests.md - 12 tests
- data/cars.txt - sample data saved by the program
- AI_LOG.md - AI use log
- design.fprg, design.png - Flowgorithm chart of the main menu loop (options 1-4) and the search function findCar