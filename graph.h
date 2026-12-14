#ifndef GRAPH_H
#define GRAPH_H

#include "Flight.h"

#include <string>
#include <vector>
#include <unordered_map>

using namespace std;

class Graph {

private:

    // Adjacency list
    unordered_map<string, vector<Flight>> adjacencyList;

    // Check whether city exists
    bool cityExists(const string& city) const;

public:

    // Dynamic city addition
    void addCity(const string& city);

    // Dynamic flight addition
    void addFlight(const string& source,
                   const string& destination,
                   double travelTime,
                   double fare);

    // Display complete flight network
    void displayNetwork() const;

    // BFS: minimum number of stops
    vector<string> bfsMinimumStops(
        const string& source,
        const string& destination
    ) const;

    // Dijkstra: cheapest route
    vector<string> dijkstraByFare(
        const string& source,
        const string& destination
    ) const;

    // Dijkstra: fastest route
    vector<string> dijkstraByTime(
        const string& source,
        const string& destination
    ) const;

    // Dijkstra with user constraints
    vector<string> dijkstraWithFilters(
        const string& source,
        const string& destination,
        double maxFare,
        double maxTravelTime
    ) const;

    // Calculate total fare of a route
    double calculateFare(
        const vector<string>& path
    ) const;

    // Calculate total travel time
    double calculateTravelTime(
        const vector<string>& path
    ) const;

    // Number of stops
    int calculateStops(
        const vector<string>& path
    ) const;

    // Display route information
    void displayRoute(
        const vector<string>& path
    ) const;
};

#endif