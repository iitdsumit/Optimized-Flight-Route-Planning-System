#ifndef FLIGHT_H
#define FLIGHT_H

#include <string>

using namespace std;

class Flight {
private:
    string source;
    string destination;
    double travelTime;
    double fare;

public:
    Flight();
    
    Flight(const string& source,
           const string& destination,
           double travelTime,
           double fare);

    string getSource() const;
    string getDestination() const;
    double getTravelTime() const;
    double getFare() const;

    string toString() const;
};

#endif