#include <iostream>
#include <iomanip>
#include <string>
#include <vector>
#include <cmath>

using namespace std;

// ==========================================
// Constants
// ==========================================
const double HOME_PRICE = 0.58;
const double FAST_PRICE = 1.50;
const double PETROL_CONSUMPTION = 6.5; // Liters per 100km
const double RON95 = 3.47;
const double RON97 = 4.10;
const double HOME_CHARGER = 7.0;       // kW
const double FAST_CHARGER = 60.0;      // kW

// ==========================================
// Structures
// ==========================================
struct EV {
    string model;
    double price;
    double range;
    double battery;
    double consumption;
    int seats;
    int type; // 1 = Sedan, 2 = SUV, 3 = Hatchback
};

// ==========================================
// Global Database
// ==========================================
const int DB_SIZE = 8;
EV evDatabase[DB_SIZE] = {
    {"BYD Dolphin", 100000, 410, 44.9, 13.0, 5, 3},
    {"BYD Atto 3", 150000, 420, 60.5, 15.5, 5, 2},
    {"BYD Seal", 180000, 570, 82.5, 14.5, 5, 1},
    {"Tesla Model 3", 190000, 513, 60.0, 14.0, 5, 1},
    {"Tesla Model Y", 210000, 533, 75.0, 15.5, 5, 2},
    {"BMW iX", 420000, 630, 111.5, 18.0, 5, 2},
    {"Hyundai IONIQ 5", 190000, 507, 72.6, 16.0, 5, 2},
    {"MINI Cooper SE", 190000, 402, 54.2, 15.0, 4, 3}
};

// ==========================================
// Function Prototypes
// ==========================================
void displayHeader(string title);
void clearScreen();
int selectFromDatabase();
void smartTripPlanner();
void evPurchaseAdvisor();
void chargingTimeCalculator();
void monthlyCostComparison();
void aboutEV();

// ==========================================
// Main Function
// ==========================================
int main() {
    int choice;
    do {
        // clearScreen(); // Uncomment if running in a terminal that supports system("clear") or system("cls")
        cout << "\n==============================================================\n";
        cout << "                 EV SMART ASSISTANT v1.0\n";
        cout << "      Electric Vehicle Planning & Recommendation System\n";
        cout << "==============================================================\n\n";
        cout << "Welcome!\n\nPlease select a service\n\n";
        cout << "1. Smart Trip Planner\n";
        cout << "2. EV Purchase Advisor\n";
        cout << "3. Charging Time Calculator\n";
        cout << "4. Monthly Cost Comparison\n";
        cout << "5. About Electric Vehicles\n";
        cout << "6. Exit\n\n";
        cout << "==============================================================\n";
        cout << "Enter your choice : ";
        
        cin >> choice;
        
        // Input validation
        if(cin.fail()) {
            cin.clear();
            cin.ignore(10000, '\n');
            choice = 0;
        }

        switch (choice) {
            case 1: smartTripPlanner(); break;
            case 2: evPurchaseAdvisor(); break;
            case 3: chargingTimeCalculator(); break;
            case 4: monthlyCostComparison(); break;
            case 5: aboutEV(); break;
            case 6:
                cout << "\n==================================================\n";
                cout << "Thank you for using\n\nEV SMART ASSISTANT\n\n";
                cout << "Drive Green\nSave Money\nProtect Our Planet\n";
                cout << "==================================================\n";
                break;
            default:
                cout << "Invalid choice! Please try again.\n";
        }
    } while (choice != 6);

    return 0;
}

// ==========================================
// Helper Functions
// ==========================================
void displayHeader(string title) {
    cout << "\n==================================================\n";
    cout << title << "\n";
    cout << "==================================================\n\n";
}

int selectFromDatabase() {
    cout << "Available Models\n\n";
    for (int i = 0; i < DB_SIZE; i++) {
        cout << i + 1 << ". " << evDatabase[i].model << "\n";
    }
    cout << "\nChoice : ";
    int choice;
    cin >> choice;
    if (choice >= 1 && choice <= DB_SIZE) {
        return choice - 1;
    }
    return -1;
}

// ==========================================
// OPTION 1: Smart Trip Planner
// ==========================================
void smartTripPlanner() {
    displayHeader("SMART TRIP PLANNER");
    
    cout << "Choose Vehicle\n\n1. Select from EV Database\n2. Enter Custom EV\n\nChoice : ";
    int vChoice;
    cin >> vChoice;

    string modelName;
    double batteryCap, avgConsumption;

    if (vChoice == 1) {
        int dbIndex = selectFromDatabase();
        if (dbIndex == -1) {
            cout << "Invalid selection.\n";
            return;
        }
        modelName = evDatabase[dbIndex].model;
        batteryCap = evDatabase[dbIndex].battery;
        avgConsumption = evDatabase[dbIndex].consumption;
    } else {
        cout << "Enter EV Model : ";
        cin.ignore();
        getline(cin, modelName);
        cout << "Battery Capacity (kWh): ";
        cin >> batteryCap;
        cout << "Average Consumption (kWh/100km): ";
        cin >> avgConsumption;
    }

    double distance, currentBatPct;
    cout << "\nTrip Distance (km): ";
    cin >> distance;
    cout << "Current Battery (%): ";
    cin >> currentBatPct;

    // Calculations
    double batteryAvailable = batteryCap * (currentBatPct / 100.0);
    double energyNeeded = (distance / 100.0) * avgConsumption;
    double batteryRemaining = batteryAvailable - energyNeeded;
    double remainingPct = (batteryRemaining / batteryCap) * 100.0;
    
    double homeCost = energyNeeded * HOME_PRICE;
    double fastCost = energyNeeded * FAST_PRICE;
    
    double petrolLitersNeeded = (distance / 100.0) * PETROL_CONSUMPTION;
    double ron95Cost = petrolLitersNeeded * RON95;
    double ron97Cost = petrolLitersNeeded * RON97;

    // Output
    cout << fixed << setprecision(2);
    displayHeader("TRIP ANALYSIS RESULT");
    cout << "Vehicle\t\t\t" << modelName << "\n";
    cout << "Battery Capacity\t" << batteryCap << " kWh\n";
    cout << "Trip Distance\t\t" << distance << " km\n";
    cout << "Current Battery\t\t" << currentBatPct << "%\n\n";
    
    cout << "Battery Available\t" << batteryAvailable << " kWh\n";
    cout << "Energy Required\t\t" << energyNeeded << " kWh\n";
    cout << "Battery Remaining\t" << batteryRemaining << " kWh\n";
    cout << "Estimated Battery %\t" << (remainingPct > 0 ? remainingPct : 0) << "%\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Charging Cost\n";
    cout << "Home Charging\t\tRM" << homeCost << "\n";
    cout << "Fast Charging\t\tRM" << fastCost << "\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Equivalent Petrol Cost\n";
    cout << "RON95\t\t\tRM" << ron95Cost << "\n";
    cout << "RON97\t\t\tRM" << ron97Cost << "\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Savings (Compared with RON95)\n";
    cout << "Home Charging\t\tSave RM" << (ron95Cost - homeCost) << "\n";
    cout << "Fast Charging\t\tSave RM" << (ron95Cost - fastCost) << "\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Recommendation\n";
    if (remainingPct < 0) {
        cout << "\nWarning: Battery is insufficient for this trip.\nPlease recharge before travelling.\n";
    } else if (remainingPct < 20) {
        cout << "\nWarning: Battery will be below 20%.\nPlease recharge before travelling.\n";
    } else {
        cout << "Y Battery is sufficient.\n";
        cout << "Y Home charging is the cheapest option.\n";
        cout << "Y Enjoy your trip.\n";
    }
    cout << "==================================================\n";
}

// ==========================================
// OPTION 2: EV Purchase Advisor
// ==========================================
void evPurchaseAdvisor() {
    displayHeader("EV PURCHASE ADVISOR");
    
    double budget;
    int familyMembers, vehicleType;
    double dailyDistance;

    cout << "Budget (RM): ";
    cin >> budget;
    cout << "Family Members: ";
    cin >> familyMembers;
    cout << "Daily Travel Distance (km): ";
    cin >> dailyDistance;
    cout << "Preferred Vehicle Type\n1 Sedan\n2 SUV\n3 Hatchback\nChoice : ";
    cin >> vehicleType;

    displayHeader("TOP RECOMMENDATIONS");
    bool foundAny = false;
    int rank = 1;

    for (int i = 0; i < DB_SIZE; i++) {
        bool matchType = (evDatabase[i].type == vehicleType);
        bool matchSeats = (evDatabase[i].seats >= familyMembers);
        bool matchRange = (evDatabase[i].range >= dailyDistance);
        
        if (matchType && matchSeats && matchRange) {
            foundAny = true;
            cout << rank << ". " << evDatabase[i].model << "\n";
            
            if (evDatabase[i].price <= budget) {
                cout << "[ Recommended ]\n";
            } else {
                cout << "[ Over Budget by RM" << (evDatabase[i].price - budget) << " ]\n";
            }
            
            cout << "Price\t\tRM" << fixed << setprecision(2) << evDatabase[i].price << "\n";
            cout << "Range\t\t" << fixed << setprecision(0) << evDatabase[i].range << " km\n";
            cout << "Seats\t\t" << evDatabase[i].seats << "\n";
            
            double estMonthlyCharging = (dailyDistance * 30.0 / 100.0) * evDatabase[i].consumption * HOME_PRICE;
            cout << "Est. Monthly Charging\tRM" << fixed << setprecision(2) << estMonthlyCharging << "\n";
            
            cout << "Reason\n";
            if (evDatabase[i].price <= budget) cout << "Y Within Budget\n";
            cout << "Y Suitable for Family\n";
            cout << "--------------------------------------------\n";
            rank++;
        }
    }
    
    if (!foundAny) {
        cout << "No exact matches found. Try adjusting your budget or vehicle type.\n";
    }
    cout << "==================================================\n";
}

// ==========================================
// OPTION 3: Charging Time Calculator
// ==========================================
void chargingTimeCalculator() {
    displayHeader("CHARGING TIME CALCULATOR");
    
    cout << "Choose Vehicle\n1 Database\n2 Custom EV\nChoice : ";
    int vChoice;
    cin >> vChoice;

    string modelName;
    double batteryCap;

    if (vChoice == 1) {
        int dbIndex = selectFromDatabase();
        if (dbIndex == -1) return;
        modelName = evDatabase[dbIndex].model;
        batteryCap = evDatabase[dbIndex].battery;
    } else {
        cout << "Enter EV Model : ";
        cin.ignore();
        getline(cin, modelName);
        cout << "Battery Capacity (kWh): ";
        cin >> batteryCap;
    }

    double currentBatPct, targetBatPct;
    cout << "\nCurrent Battery (%): ";
    cin >> currentBatPct;
    cout << "Target Battery (%): ";
    cin >> targetBatPct;

    if (targetBatPct <= currentBatPct) {
        cout << "Target battery must be higher than current battery!\n";
        return;
    }

    double energyNeeded = batteryCap * ((targetBatPct - currentBatPct) / 100.0);
    double homeTime = energyNeeded / HOME_CHARGER; // in hours
    double fastTime = energyNeeded / FAST_CHARGER; // in hours
    int fastMinutes = round(fastTime * 60);

    double homeCost = energyNeeded * HOME_PRICE;
    double fastCost = energyNeeded * FAST_PRICE;

    displayHeader("CHARGING RESULT");
    cout << fixed << setprecision(2);
    cout << "Vehicle\t\t\t" << modelName << "\n";
    cout << "Battery Capacity\t" << batteryCap << " kWh\n";
    cout << "Current Battery\t\t" << currentBatPct << "%\n";
    cout << "Target Battery\t\t" << targetBatPct << "%\n";
    cout << "Energy Needed\t\t" << energyNeeded << " kWh\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Charging Comparison\n\n";
    cout << "Home Charging (7 kW)\n";
    cout << "Time\t\t" << fixed << setprecision(1) << homeTime << " Hours\n";
    cout << "Cost\t\tRM" << fixed << setprecision(2) << homeCost << "\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Fast Charging (60 kW)\n";
    cout << "Time\t\t" << fastMinutes << " Minutes\n";
    cout << "Cost\t\tRM" << fastCost << "\n";
    cout << "--------------------------------------------------\n";
    
    cout << "Recommendation\n";
    cout << "Use Home Charging if charging overnight.\n";
    cout << "Use Fast Charging for emergency travel.\n";
    cout << "==================================================\n";
}

// ==========================================
// OPTION 4: MONTHLY COST COMPARISON
// ==========================================
void monthlyCostComparison() {
    displayHeader("MONTHLY COST COMPARISON");
    
    double monthlyDistance;
    cout << "Monthly Distance (km): ";
    cin >> monthlyDistance;

    // Assume average EV consumption of 15 kWh/100km for generalized calculation
    double evEnergy = (monthlyDistance / 100.0) * 15.0;
    double evCost = evEnergy * HOME_PRICE;

    double petrolLiters = (monthlyDistance / 100.0) * PETROL_CONSUMPTION;
    double petrolCost = petrolLiters * RON95;

    double monthlySavings = petrolCost - evCost;
    double annualSavings = monthlySavings * 12;
    
    // Rough estimate: Petrol car emits ~2.31 kg CO2 per liter. EV emits less (grid dependent, but for projection we'll use a standard offset)
    // Here we use a simplified estimation factor based on the rubric (approx 166g CO2 per km saved)
    double carbonReduction = monthlyDistance * 12 * 0.166; 

    displayHeader("MONTHLY COST COMPARISON RESULT");
    cout << fixed << setprecision(2);
    cout << "Monthly Distance\t" << fixed << setprecision(0) << monthlyDistance << " km\n\n";
    
    cout << "Electric Vehicle\n";
    cout << "Charging Cost\t\tRM" << fixed << setprecision(2) << evCost << "\n\n";
    
    cout << "Petrol Vehicle\n";
    cout << "Fuel Cost (RON95)\tRM" << petrolCost << "\n\n";
    
    cout << "Monthly Savings\t\tRM" << monthlySavings << "\n";
    cout << "Annual Savings\t\tRM" << annualSavings << "\n\n";
    
    cout << "Carbon Reduction\tApprox. " << fixed << setprecision(0) << carbonReduction << " kg CO2/year\n\n";
    
    cout << "Recommendation\nElectric Vehicle is more economical.\n";
    cout << "==================================================\n";
}

// ==========================================
// OPTION 5: ABOUT
// ==========================================
void aboutEV() {
    displayHeader("ABOUT ELECTRIC VEHICLES");
    cout << "Electric Vehicles (EVs) use rechargeable\n";
    cout << "battery packs instead of petrol engines.\n\n";
    cout << "Advantages\n";
    cout << "Y Lower running cost\n";
    cout << "Y Eco-friendly\n";
    cout << "Y Quiet operation\n";
    cout << "Y Lower maintenance\n\n";
    cout << "Popular Brands\n";
    cout << "- Tesla\n- BYD\n- BMW\n- Hyundai\n- Mercedes-Benz\n\n";
    cout << "Thank you for supporting sustainable transportation.\n";
    cout << "==================================================\n";
}