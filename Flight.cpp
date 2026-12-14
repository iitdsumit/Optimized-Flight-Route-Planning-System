#include "Flight.h"
#include <sstream>
#include <iomanip>

Flight::Flight() {
    source = "";
    destination = "";
    travelTime = 0.0;
    fare = 0.0;
}

Flight::Flight(const string& source,
               const string& destination,
               double travelTime,
               double fare) {

    this->source = source;
    this->destination = destination;
    this->travelTime = travelTime;
    this->fare = fare;
}

string Flight::getSource() const {
    return source;
}

string Flight::getDestination() const {
    return destination;
}

double Flight::getTravelTime() const {
    return travelTime;
}

double Flight::getFare() const {
    return fare;
}

string Flight::toString() const {

    stringstream ss;

    ss << source << " -> "
       << destination
       << " | Time: "
       << fixed << setprecision(1)
       << travelTime
       << " hrs"
       << " | Fare: ₹"
       << fixed << setprecision(2)
       << fare;

    return ss.str();
}