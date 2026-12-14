#include "graph.h"

#include <iostream>
#include <string>
#include <limits>

using namespace std;


// ============================================================
// Clear invalid input
// ============================================================

void clearInputBuffer() {

    cin.clear();

    cin.ignore(
        numeric_limits<streamsize>::max(),
        '\n'
    );
}


// ============================================================
// Display main menu
// ============================================================

void displayMenu() {

    cout << "\n";
    cout << "============================================\n";
    cout << "       FLIGHT ROUTE PLANNING SYSTEM\n";
    cout << "============================================\n";

    cout << "1. Add City\n";
    cout << "2. Add Flight\n";
    cout << "3. Display Flight Network\n";
    cout << "4. Find Minimum-Stop Route\n";
    cout << "5. Find Cheapest Route\n";
    cout << "6. Find Fastest Route\n";
    cout << "7. Find Route with Constraints\n";
    cout << "8. Exit\n";

    cout << "============================================\n";
    cout << "Enter your choice: ";
}


// ============================================================
// Main function
// ============================================================

int main() {

    Graph graph;

    int choice;

    cout << "\n";
    cout << "============================================\n";
    cout << "   WELCOME TO FLIGHT ROUTE PLANNER\n";
    cout << "============================================\n";

    while (true) {

        displayMenu();

        cin >> choice;

        if (cin.fail()) {

            cout << "\nInvalid input. "
                 << "Please enter a number.\n";

            clearInputBuffer();

            continue;
        }

        // ====================================================
        // 1. Add City
        // ====================================================

        if (choice == 1) {

            string city;

            cout << "\nEnter city name: ";
            cin >> city;

            graph.addCity(city);
        }


        // ====================================================
        // 2. Add Flight
        // ====================================================

        else if (choice == 2) {

            string source;
            string destination;

            double travelTime;
            double fare;

            cout << "\nEnter source city: ";
            cin >> source;

            cout << "Enter destination city: ";
            cin >> destination;

            cout << "Enter travel time (hours): ";
            cin >> travelTime;

            if (cin.fail()) {

                cout << "Invalid travel time.\n";
                clearInputBuffer();

                continue;
            }

            cout << "Enter fare (₹): ";
            cin >> fare;

            if (cin.fail()) {

                cout << "Invalid fare.\n";
                clearInputBuffer();

                continue;
            }

            graph.addFlight(
                source,
                destination,
                travelTime,
                fare
            );
        }


        // ====================================================
        // 3. Display Flight Network
        // ====================================================

        else if (choice == 3) {

            graph.displayNetwork();
        }


        // ====================================================
        // 4. Minimum-Stop Route
        // ====================================================

        else if (choice == 4) {

            string source;
            string destination;

            cout << "\nEnter source city: ";
            cin >> source;

            cout << "Enter destination city: ";
            cin >> destination;

            vector<string> route =
                graph.bfsMinimumStops(
                    source,
                    destination
                );

            cout << "\nMinimum-stop route:\n";

            graph.displayRoute(route);
        }


        // ====================================================
        // 5. Cheapest Route
        // ====================================================

        else if (choice == 5) {

            string source;
            string destination;

            cout << "\nEnter source city: ";
            cin >> source;

            cout << "Enter destination city: ";
            cin >> destination;

            vector<string> route =
                graph.dijkstraByFare(
                    source,
                    destination
                );

            cout << "\nCheapest route:\n";

            graph.displayRoute(route);
        }


        // ====================================================
        // 6. Fastest Route
        // ====================================================

        else if (choice == 6) {

            string source;
            string destination;

            cout << "\nEnter source city: ";
            cin >> source;

            cout << "Enter destination city: ";
            cin >> destination;

            vector<string> route =
                graph.dijkstraByTime(
                    source,
                    destination
                );

            cout << "\nFastest route:\n";

            graph.displayRoute(route);
        }


        // ====================================================
        // 7. Route with Constraints
        // ====================================================

        else if (choice == 7) {

            string source;
            string destination;

            double maxFare;
            double maxTravelTime;

            cout << "\nEnter source city: ";
            cin >> source;

            cout << "Enter destination city: ";
            cin >> destination;

            cout << "Enter maximum total fare (₹): ";
            cin >> maxFare;

            if (cin.fail()) {

                cout << "Invalid fare.\n";
                clearInputBuffer();

                continue;
            }

            cout << "Enter maximum travel time (hours): ";
            cin >> maxTravelTime;

            if (cin.fail()) {

                cout << "Invalid travel time.\n";
                clearInputBuffer();

                continue;
            }

            vector<string> route =
                graph.dijkstraWithFilters(
                    source,
                    destination,
                    maxFare,
                    maxTravelTime
                );

            cout << "\nFiltered route:\n";

            graph.displayRoute(route);
        }


        // ====================================================
        // 8. Exit
        // ====================================================

        else if (choice == 8) {

            cout << "\nThank you for using "
                 << "Flight Route Planning System!\n";

            break;
        }


        // ====================================================
        // Invalid menu option
        // ====================================================

        else {

            cout << "\nInvalid choice. "
                 << "Please select 1-8.\n";
        }
    }

    return 0;
}