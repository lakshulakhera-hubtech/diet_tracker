// Diet Plan & Calorie Tracker
// Concepts: structures, function overloading, file handling, formatted I/O
// Build:  g++ -std=c++11 -Wall -o diet_tracker diet_tracker.cpp
// Run:    ./diet_tracker        (meals are appended to dietlog.txt)

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <iomanip>
#include <ctime>

using namespace std;

// ---------------------------------------------------------------- structures

struct FoodItem {
    string name;
    double calories = 0;
    double protein  = 0;   // grams
    double carbs    = 0;   // grams
};

struct Meal {
    string type;               // Breakfast / Lunch / Dinner / Snack
    vector<FoodItem> items;
};

// One line of the log file = one food item eaten in one meal on one date.
struct LogEntry {
    string date;               // YYYY-MM-DD
    string mealType;
    FoodItem food;
};

struct Totals {
    double calories = 0, protein = 0, carbs = 0;
};

// ------------------------------------------------------------- DietTracker

class DietTracker {
private:
    string logFile;
    double dailyTarget;        // calories per day

    // ---- date helpers
    static string dateString(const tm& t) {
        char buf[16];
        strftime(buf, sizeof(buf), "%Y-%m-%d", &t);
        return string(buf);
    }

public:
    DietTracker(const string& file = "dietlog.txt", double target = 2000)
        : logFile(file), dailyTarget(target) {}

    void   setTarget(double t) { dailyTarget = t; }
    double getTarget() const   { return dailyTarget; }

    // Date n days before today (0 = today)
    static string dateDaysAgo(int n) {
        time_t now = time(nullptr);
        tm t = *localtime(&now);
        t.tm_mday -= n;
        mktime(&t);            // normalises month/year rollover
        return dateString(t);
    }

    // ---- file operations

    // Append every item of a meal to the log, stamped with the date.
    // Format:  date|mealType|name|calories|protein|carbs
    bool appendMeal(const Meal& meal, const string& date) const {
        ofstream out(logFile.c_str(), ios::app);
        if (!out) return false;
        for (size_t i = 0; i < meal.items.size(); i++) {
            const FoodItem& f = meal.items[i];
            out << date << '|' << meal.type << '|' << f.name << '|'
                << f.calories << '|' << f.protein << '|' << f.carbs << '\n';
        }
        return true;
    }

    vector<LogEntry> readLog() const {
        vector<LogEntry> entries;
        ifstream in(logFile.c_str());
        string line;
        while (getline(in, line)) {
            if (line.empty()) continue;
            stringstream ss(line);
            string cal, pro, carb;
            LogEntry e;
            getline(ss, e.date, '|');
            getline(ss, e.mealType, '|');
            getline(ss, e.food.name, '|');
            getline(ss, cal, '|');
            getline(ss, pro, '|');
            getline(ss, carb, '|');
            try {
                e.food.calories = stod(cal);
                e.food.protein  = stod(pro);
                e.food.carbs    = stod(carb);
            } catch (...) {
                continue;      // skip a corrupted line
            }
            entries.push_back(e);
        }
        return entries;
    }

    // ---- overloaded totalCalories()

    // 1) total for a single meal (in memory)
    double totalCalories(const Meal& meal) const {
        double sum = 0;
        for (size_t i = 0; i < meal.items.size(); i++)
            sum += meal.items[i].calories;
        return sum;
    }

    // 2) total for one day (read from file)
    double totalCalories(const string& date) const {
        return dayTotals(date).calories;
    }

    // 3) total for the last `days` days including today (read from file)
    double totalCalories(int days) const {
        double sum = 0;
        for (int i = 0; i < days; i++)
            sum += totalCalories(dateDaysAgo(i));
        return sum;
    }

    // calories + protein + carbs for one day
    Totals dayTotals(const string& date) const {
        Totals t;
        vector<LogEntry> log = readLog();
        for (size_t i = 0; i < log.size(); i++) {
            if (log[i].date == date) {
                t.calories += log[i].food.calories;
                t.protein  += log[i].food.protein;
                t.carbs    += log[i].food.carbs;
            }
        }
        return t;
    }

    // ---- reports

    void printMeal(const Meal& meal) const {
        cout << "\n" << meal.type << "\n";
        cout << left << setw(22) << "Food" << right << setw(10) << "Calories"
             << setw(10) << "Protein" << setw(10) << "Carbs" << "\n";
        cout << string(52, '-') << "\n";
        double p = 0, c = 0;
        for (size_t i = 0; i < meal.items.size(); i++) {
            const FoodItem& f = meal.items[i];
            cout << left << setw(22) << f.name.substr(0, 21) << right << fixed
                 << setprecision(1) << setw(10) << f.calories
                 << setw(9) << f.protein << "g" << setw(9) << f.carbs << "g\n";
            p += f.protein; c += f.carbs;
        }
        cout << string(52, '-') << "\n";
        cout << left << setw(22) << "Meal total" << right << setw(10)
             << totalCalories(meal) << setw(9) << p << "g" << setw(9) << c << "g\n";
    }

    void printDaySummary(const string& date) const {
        vector<LogEntry> log = readLog();
        cout << "\n=== Nutrition log for " << date << " ===\n";
        bool any = false;
        for (size_t i = 0; i < log.size(); i++) {
            if (log[i].date != date) continue;
            if (!any) {
                cout << left << setw(11) << "Meal" << setw(22) << "Food" << right
                     << setw(10) << "Calories" << setw(9) << "Protein"
                     << setw(9) << "Carbs" << "\n";
                cout << string(61, '-') << "\n";
                any = true;
            }
            cout << left << setw(11) << log[i].mealType << setw(22)
                 << log[i].food.name.substr(0, 21) << right << fixed
                 << setprecision(1) << setw(10) << log[i].food.calories
                 << setw(8) << log[i].food.protein << "g"
                 << setw(8) << log[i].food.carbs << "g\n";
        }
        if (!any) { cout << "No meals logged for this date.\n"; return; }

        Totals t = dayTotals(date);
        cout << string(61, '-') << "\n";
        cout << left << setw(33) << "Day total" << right << setw(10) << t.calories
             << setw(8) << t.protein << "g" << setw(8) << t.carbs << "g\n";
        printTargetComparison(t.calories);
    }

    void printTargetComparison(double calories) const {
        double diff = calories - dailyTarget;
        cout << "Target: " << setprecision(0) << dailyTarget << " kcal  |  ";
        if (diff > dailyTarget * 0.05)
            cout << "OVER by " << diff << " kcal\n";
        else if (diff < -dailyTarget * 0.05)
            cout << "UNDER by " << -diff << " kcal\n";
        else
            cout << "ON TARGET (within 5%)\n";
    }

    void printWeeklySummary(int days = 7) const {
        cout << "\n=== Weekly nutrition summary (last " << days << " days) ===\n";
        cout << left << setw(12) << "Date" << right << setw(10) << "Calories"
             << setw(10) << "Protein" << setw(10) << "Carbs"
             << setw(10) << "Target" << "  Status\n";
        cout << string(66, '-') << "\n";

        int daysLogged = 0, daysOnTarget = 0;
        for (int i = days - 1; i >= 0; i--) {
            string d = dateDaysAgo(i);
            Totals t = dayTotals(d);
            string status;
            if (t.calories == 0)                         status = "no data";
            else {
                daysLogged++;
                double diff = t.calories - dailyTarget;
                if (diff > dailyTarget * 0.05)           status = "over";
                else if (diff < -dailyTarget * 0.05)     status = "under";
                else { status = "on target"; daysOnTarget++; }
            }
            cout << left << setw(12) << d << right << fixed << setprecision(0)
                 << setw(10) << t.calories << setw(9) << t.protein << "g"
                 << setw(9) << t.carbs << "g" << setw(10) << dailyTarget
                 << "  " << status << "\n";
        }
        cout << string(66, '-') << "\n";

        double total = totalCalories(days);          // overload #3
        cout << "Total calories : " << setprecision(0) << total << " kcal\n";
        if (daysLogged > 0)
            cout << "Daily average  : " << total / daysLogged
                 << " kcal (over " << daysLogged << " logged days)\n";
        cout << "Days on target : " << daysOnTarget << " / " << daysLogged << "\n";
    }
};

// ------------------------------------------------------------ input helpers

double readNumber(const string& prompt) {
    while (true) {
        cout << prompt;
        string s;
        if (!getline(cin, s)) return 0;       // EOF: stop looping
        try {
            size_t pos;
            double v = stod(s, &pos);
            if (pos == s.size() && v >= 0) return v;
        } catch (...) {}
        cout << "  Please enter a non-negative number.\n";
    }
}

Meal readMeal() {
    Meal meal;
    cout << "\nMeal type: 1) Breakfast  2) Lunch  3) Dinner  4) Snack\n";
    int choice = (int)readNumber("Choose (1-4): ");
    const char* types[] = {"Breakfast", "Lunch", "Dinner", "Snack"};
    meal.type = (choice >= 1 && choice <= 4) ? types[choice - 1] : "Snack";

    while (true) {
        FoodItem f;
        cout << "Food name (blank to finish meal): ";
        if (!getline(cin, f.name) || f.name.empty()) break;
        for (size_t i = 0; i < f.name.size(); i++)
            if (f.name[i] == '|') f.name[i] = '-';   // '|' is our field separator
        f.calories = readNumber("  Calories (kcal): ");
        f.protein  = readNumber("  Protein (g): ");
        f.carbs    = readNumber("  Carbohydrates (g): ");
        meal.items.push_back(f);
    }
    return meal;
}

// --------------------------------------------------------------------- main

int main() {
    DietTracker tracker("dietlog.txt");

    cout << "=====================================\n"
         << "   Diet Plan & Calorie Tracker\n"
         << "=====================================\n";
    tracker.setTarget(readNumber("Daily calorie target (kcal): "));

    while (true) {
        cout << "\n1) Log a meal\n"
             << "2) Today's summary\n"
             << "3) Weekly summary\n"
             << "4) Change daily target\n"
             << "5) Exit\n";
        int choice = (int)readNumber("Choose: ");

        if (choice == 1) {
            Meal meal = readMeal();
            if (meal.items.empty()) {
                cout << "Nothing logged.\n";
                continue;
            }
            tracker.printMeal(meal);
            if (tracker.appendMeal(meal, DietTracker::dateDaysAgo(0)))
                cout << "Meal saved to dietlog.txt\n";
            else
                cout << "Error: could not write to dietlog.txt\n";
        } else if (choice == 2) {
            tracker.printDaySummary(DietTracker::dateDaysAgo(0));
        } else if (choice == 3) {
            tracker.printWeeklySummary(7);
        } else if (choice == 4) {
            tracker.setTarget(readNumber("New daily target (kcal): "));
        } else if (choice == 5) {
            cout << "Stay healthy!\n";
            break;
        } else {
            cout << "Invalid choice.\n";
        }
    }
    return 0;
}
