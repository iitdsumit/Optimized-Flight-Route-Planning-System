#include "graph.h"
#include <iostream>
#include <queue>
#include <limits>
#include <algorithm>
#include <functional>

using namespace std;

// Check whether a city exists

bool Graph::cityExists(const string& city) const {
    return adjacencyList.find(city) != adjacencyList.end();
}

// Add a city dynamically

void Graph::addCity(const string& city) {

    if (city.empty()) {
        cout << "City name cannot be empty.\n";
        return;
    }

    if (cityExists(city)) {
        cout << "City already exists: " << city << "\n";
        return;
    }

    adjacencyList[city] = {};

    cout << "City added successfully: " << city << "\n";
}

// Add a flight dynamically

void Graph::addFlight(
    const string& source,
    const string& destination,
    double travelTime,
    double fare
) {

    if (!cityExists(source)) {
        adjacencyList[source] = {};
    }

    if (!cityExists(destination)) {
        adjacencyList[destination] = {};
    }

    if (travelTime <= 0) {
        cout << "Travel time must be positive.\n";
        return;
    }

    if (fare < 0) {
        cout << "Fare cannot be negative.\n";
        return;
    }

    Flight flight(
        source,
        destination,
        travelTime,
        fare
    );

    adjacencyList[source].push_back(flight);

    cout << "Flight added successfully: "
         << source
         << " -> "
         << destination
         << "\n";
}

// Display complete flight network

void Graph::displayNetwork() const {

    cout << "\n========================================\n";
    cout << "          FLIGHT NETWORK\n";
    cout << "========================================\n";

    if (adjacencyList.empty()) {
        cout << "No cities available.\n";
        return;
    }

    for (const auto& entry : adjacencyList) {

        const string& city = entry.first;

        cout << "\n" << city << ":\n";

        if (entry.second.empty()) {
            cout << "  No outgoing flights\n";
            continue;
        }

        for (const Flight& flight : entry.second) {

            cout << "  "
                 << flight.getDestination()
                 << " | Time: "
                 << flight.getTravelTime()
                 << " hrs"
                 << " | Fare: ₹"
                 << flight.getFare()
                 << "\n";
        }
    }

    cout << "\n========================================\n";
}


// ============================================================
// BFS - Find route with minimum number of stops
// ============================================================

vector<string> Graph::bfsMinimumStops(const string& source,const string& destination) const {

    if (!cityExists(source) || !cityExists(destination)) {
        return {};
    }

    queue<string> q;

    unordered_map<string, bool> visited;
    unordered_map<string, string> parent;

    q.push(source);

    visited[source] = true;
    parent[source] = "";

    while (!q.empty()) {

        string current = q.front();
        q.pop();

        if (current == destination) {
            break;
        }

        for (const Flight& flight : adjacencyList.at(current)) {

            string nextCity = flight.getDestination();

            if (!visited[nextCity]) {

                visited[nextCity] = true;

                parent[nextCity] = current;

                q.push(nextCity);
            }
        }
    }

    // Destination was not reached
    if (!visited[destination]) {
        return {};
    }

    // Reconstruct path
    vector<string> path;

    string current = destination;

    while (current != "") {

        path.push_back(current);

        current = parent[current];
    }

    reverse(path.begin(), path.end());

    return path;
}


// ============================================================
// Dijkstra - Find cheapest route
// Weight = flight fare
// ============================================================

vector<string> Graph::dijkstraByFare(
    const string& source,
    const string& destination
) const {

    if (!cityExists(source) || !cityExists(destination)) {
        return {};
    }

    const double INF =
        numeric_limits<double>::infinity();

    unordered_map<string, double> distance;
    unordered_map<string, string> parent;

    // Initialize distances
    for (const auto& entry : adjacencyList) {

        distance[entry.first] = INF;
    }

    distance[source] = 0.0;
    parent[source] = "";

    // Min-priority queue
    priority_queue<
        pair<double, string>,
        vector<pair<double, string>>,
        greater<pair<double, string>>
    > pq;

    pq.push({0.0, source});

    while (!pq.empty()) {

        pair<double, string> current = pq.top();
        pq.pop();

        double currentDistance = current.first;
        string currentCity = current.second;

        // Ignore outdated entry
        if (currentDistance > distance[currentCity]) {
            continue;
        }

        if (currentCity == destination) {
            break;
        }

        for (const Flight& flight :
             adjacencyList.at(currentCity)) {

            string nextCity =
                flight.getDestination();

            // Fare is the edge weight
            double newDistance =
                currentDistance + flight.getFare();

            if (newDistance < distance[nextCity]) {

                distance[nextCity] = newDistance;

                parent[nextCity] = currentCity;

                pq.push({
                    newDistance,
                    nextCity
                });
            }
        }
    }

    // No route exists
    if (distance[destination] == INF) {
        return {};
    }

    // Reconstruct route
    vector<string> path;

    string current = destination;

    while (current != "") {

        path.push_back(current);

        current = parent[current];
    }

    reverse(path.begin(), path.end());

    return path;
}


// ============================================================
// Dijkstra - Find fastest route
// Weight = travel time
// ============================================================

vector<string> Graph::dijkstraByTime(
    const string& source,
    const string& destination
) const {

    if (!cityExists(source) || !cityExists(destination)) {
        return {};
    }

    const double INF =
        numeric_limits<double>::infinity();

    unordered_map<string, double> distance;
    unordered_map<string, string> parent;

    // Initialize distances
    for (const auto& entry : adjacencyList) {

        distance[entry.first] = INF;
    }

    distance[source] = 0.0;
    parent[source] = "";

    // Min-priority queue
    priority_queue<
        pair<double, string>,
        vector<pair<double, string>>,
        greater<pair<double, string>>
    > pq;

    pq.push({0.0, source});

    while (!pq.empty()) {

        pair<double, string> current = pq.top();
        pq.pop();

        double currentTime = current.first;
        string currentCity = current.second;

        // Ignore outdated entry
        if (currentTime > distance[currentCity]) {
            continue;
        }

        if (currentCity == destination) {
            break;
        }

        for (const Flight& flight :
             adjacencyList.at(currentCity)) {

            string nextCity =
                flight.getDestination();

            // Travel time is the edge weight
            double newTime =
                currentTime + flight.getTravelTime();

            if (newTime < distance[nextCity]) {

                distance[nextCity] = newTime;

                parent[nextCity] = currentCity;

                pq.push({
                    newTime,
                    nextCity
                });
            }
        }
    }

    // No route exists
    if (distance[destination] == INF) {
        return {};
    }

    // Reconstruct route
    vector<string> path;

    string current = destination;

    while (current != "") {

        path.push_back(current);

        current = parent[current];
    }

    reverse(path.begin(), path.end());

    return path;
}


// ============================================================
// Dijkstra with user-defined fare/time constraints
// ============================================================

vector<string> Graph::dijkstraWithFilters(
    const string& source,
    const string& destination,
    double maxFare,
    double maxTravelTime
) const {

    if (!cityExists(source) || !cityExists(destination)) {
        return {};
    }

    const double INF =
        numeric_limits<double>::infinity();

    unordered_map<string, double> distance;
    unordered_map<string, string> parent;

    // Initialize distances
    for (const auto& entry : adjacencyList) {

        distance[entry.first] = INF;
    }

    distance[source] = 0.0;
    parent[source] = "";

    // Min-priority queue
    priority_queue<
        pair<double, string>,
        vector<pair<double, string>>,
        greater<pair<double, string>>
    > pq;

    pq.push({0.0, source});

    while (!pq.empty()) {

        pair<double, string> current = pq.top();
        pq.pop();

        double currentCost = current.first;
        string currentCity = current.second;

        // Ignore outdated entry
        if (currentCost > distance[currentCity]) {
            continue;
        }

        if (currentCity == destination) {
            break;
        }

        for (const Flight& flight :
             adjacencyList.at(currentCity)) {

            // Check individual flight fare
            if (flight.getFare() > maxFare) {
                continue;
            }

            // Check individual flight time
            if (flight.getTravelTime() > maxTravelTime) {
                continue;
            }

            string nextCity =
                flight.getDestination();

            // Calculate new total fare
            double newCost =
                currentCost + flight.getFare();

            // Total fare constraint
            if (newCost > maxFare) {
                continue;
            }

            if (newCost < distance[nextCity]) {

                distance[nextCity] = newCost;

                parent[nextCity] = currentCity;

                pq.push({
                    newCost,
                    nextCity
                });
            }
        }
    }

    // No route found
    if (distance[destination] == INF) {
        return {};
    }

    // Reconstruct route
    vector<string> path;

    string current = destination;

    while (current != "") {

        path.push_back(current);

        current = parent[current];
    }

    reverse(path.begin(), path.end());

    // Check complete route travel time
    double totalTime =
        calculateTravelTime(path);

    if (totalTime > maxTravelTime) {
        return {};
    }

    return path;
}


// ============================================================
// Calculate total fare
// ============================================================

double Graph::calculateFare(
    const vector<string>& path
) const {

    if (path.size() < 2) {
        return 0.0;
    }

    double totalFare = 0.0;

    for (size_t i = 0;
         i + 1 < path.size();
         i++) {

        const string& currentCity =
            path[i];

        const string& nextCity =
            path[i + 1];

        bool found = false;

        for (const Flight& flight :
             adjacencyList.at(currentCity)) {

            if (flight.getDestination() ==
                nextCity) {

                totalFare += flight.getFare();

                found = true;

                break;
            }
        }

        if (!found) {
            return -1.0;
        }
    }

    return totalFare;
}


// ============================================================
// Calculate total travel time
// ============================================================

double Graph::calculateTravelTime(
    const vector<string>& path
) const {

    if (path.size() < 2) {
        return 0.0;
    }

    double totalTime = 0.0;

    for (size_t i = 0;
         i + 1 < path.size();
         i++) {

        const string& currentCity =
            path[i];

        const string& nextCity =
            path[i + 1];

        bool found = false;

        for (const Flight& flight :
             adjacencyList.at(currentCity)) {

            if (flight.getDestination() ==
                nextCity) {

                totalTime +=
                    flight.getTravelTime();

                found = true;

                break;
            }
        }

        if (!found) {
            return -1.0;
        }
    }

    return totalTime;
}


// ============================================================
// Calculate number of stops
// ============================================================

int Graph::calculateStops(
    const vector<string>& path
) const {

    if (path.size() < 2) {
        return 0;
    }

    return static_cast<int>(path.size()) - 2;
}


// ============================================================
// Display route details
// ============================================================

void Graph::displayRoute(
    const vector<string>& path
) const {

    if (path.empty()) {

        cout << "\nNo route found.\n";

        return;
    }

    cout << "\n========================================\n";
    cout << "             ROUTE DETAILS\n";
    cout << "========================================\n";

    cout << "\nRoute: ";

    for (size_t i = 0;
         i < path.size();
         i++) {

        cout << path[i];

        if (i + 1 < path.size()) {
            cout << " -> ";
        }
    }

    cout << "\n";

    cout << "Total Stops: "
         << calculateStops(path)
         << "\n";

    cout << "Total Fare: ₹"
         << calculateFare(path)
         << "\n";

    cout << "Total Travel Time: "
         << calculateTravelTime(path)
         << " hours\n";

    cout << "\n========================================\n";
}