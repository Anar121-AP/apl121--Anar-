# Tests - Parking System

How to run: `gcc bd2/main.c -o bd2/parking` then `./bd2/parking` (from the repo folder).
Starting data (bd2/data/cars.txt): 1234УБА (left, fee 3000) and 5678УНА (parked).
Rate: 1000 per hour, minimum 1 hour.

| # | What is tested | Steps / input | Expected result | Actual result | Pass? |
|---|----------------|---------------|-----------------|---------------|-------|
| 1 | Load data at start + show all (menu 4) | Start the program, choose 4 | The 2 sample cars are listed | 1234УБА (left at 12:00, fee 3000) and 5678УНА (parked) were shown | Pass |
| 2 | Add car (menu 1) | Choose 1, plate `abc`, entry hour `13` | "Car added." | "Car added." | Pass |
| 3 | Show all after adding | Choose 4 | 3 cars, abc is last and "parked" | `3. abc \| in: 13:00 \| parked` | Pass |
| 4 | Save and reopen | Choose 0, run `./bd2/parking` again, choose 4 | abc is still in the list | abc was still in the list | Pass |
| 5 | Search finds a car (menu 3) | Choose 3, plate `abc` | Shows abc still parked | `abc \| in: 13:00 \| still parked` | Pass |
| 6 | Search finds nothing | Choose 3, plate `zzz` | "Car not found." | "Car not found." | Pass |
| 7 | Wrong menu input | Type the letter `a` at the menu | "Invalid choice, try again." and no crash | Message shown, program kept running | Pass |
| 8 | Wrong hour when adding | Choose 1, any plate, entry hour `abc` | "Invalid hour." and no crash | "Invalid hour." | Pass |
| 9 | Exit hour before entry hour | Choose 2, plate `abc`, exit hour `5` | "Invalid hour (must be 13-23)." | "Invalid hour (must be 13-23)." | Pass |
| 10 | Car exit and fee (menu 2) | Choose 2, plate `abc`, exit hour `16` | 3 hours, fee 3000 | "Car abc stayed 3 hour(s). Fee: 3000" | Pass |
| 11 | Sort by fee (menu 5) | Choose 5 after cars have different fees (3000, 2000, 0, 0) | Cars listed from highest fee to lowest | Order shown: 1234УБА (3000), СЁО1231 (2000), 5678УНА (parked), abc (parked) | Pass |
| 12 | Total income, recursion (menu 6) | Choose 6 | Total = sum of all fees (3000 + 2000 = 5000) | "Total income: 5000" | Pass |

## Notes
- Tests 1-6 and 10 cover the menu options, search, and the fee calculation.
- Tests 7-9 cover wrong input.
- Test 4 shows that data is saved to the file and loaded again.
- Tests 11-12 cover the sort (bubble sort) and the recursive total income.