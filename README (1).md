# Diet Plan & Calorie Tracker

A simple C++ console app to log your meals, track calories, protein and carbs, and compare your daily intake with a calorie target.

**Author:** Lakshita Lakhera (Roll No. 25EACAD052)

## Features

- Log meals (Breakfast, Lunch, Dinner, Snack) with calories, protein and carbs for each food item
- Every meal is saved to `dietlog.txt` with the date
- See today's summary and compare it with your daily calorie target
- See a weekly (7-day) summary with totals, daily average and days on target

## Concepts Used

- **Structures:** `FoodItem`, `Meal`, `LogEntry`
- **Function overloading:** three versions of `totalCalories()`
- **File handling:** appending to and reading from `dietlog.txt`
- **Classes and objects:** `DietTracker` class
- **Formatted output:** `iomanip` (`setw`, `setprecision`)

## Overloaded `totalCalories()`

| Version | What it gives |
|---|---|
| `totalCalories(const Meal&)` | Total calories of one meal |
| `totalCalories(const string& date)` | Total calories for one day (read from file) |
| `totalCalories(int days)` | Total calories for the last N days (read from file) |

## How to Run

You need a C++ compiler such as `g++`.

```bash
g++ -std=c++11 -Wall -o diet_tracker diet_tracker.cpp
./diet_tracker
```

## How to Use

1. Enter your daily calorie target when the program starts.
2. Pick an option from the menu:

```
1) Log a meal
2) Today's summary
3) Weekly summary
4) Change daily target
5) Exit
```

3. To log a meal, choose the meal type, then enter each food's name, calories, protein (g) and carbs (g). Press Enter on an empty food name to finish the meal.

## Sample Output (Weekly Summary)

```
=== Weekly nutrition summary (last 7 days) ===
Date          Calories   Protein     Carbs    Target  Status
------------------------------------------------------------------
2026-12-12        2300       40g      300g      2000  over
2026-12-13         400        8g       80g      2000  under
2026-12-14         420       18g       62g      2000  under
------------------------------------------------------------------
Total calories : 3120 kcal
Daily average  : 1040 kcal (over 3 logged days)
Days on target : 0 / 3
```

A day counts as **on target** when calories are within 5% of your target.

## Log File Format

Each line in `dietlog.txt` is one food item:

```
date|mealType|name|calories|protein|carbs
2026-12-14|Breakfast|Oats|300|10|50
```

## Files

- `diet_tracker.cpp`: the source code
- `dietlog.txt`: created automatically when you log your first meal
- `README.md`: this file
