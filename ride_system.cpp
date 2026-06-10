// Using the concepts of Object Oriented Programming (OOP) like inheritance and polymorphism a ride-sharing system was implemented to model various types of rides. 
// Classes for rides, drivers and riders were used to control ride creation, assignment and track the ride history.

#include <iostream>
#include <vector>

using namespace std;

// Base class representing a general ride
class Ride {

protected:

    // Unique identifier for ride
    int rideID;

    // Starting location of ride
    string pickupLocation;

    // Ending location of ride
    string dropoffLocation;

    // Distance of ride in kilometers
    double distance;

public:

    // Initializing ride details using constructor
    Ride(int id, string pick, string drop, double dist)
        : rideID(id), pickupLocation(pick), dropoffLocation(drop), distance(dist) {}

    // Calculating base fare for ride
    virtual double fare() {
        return distance * 10;
    }

    // Displaying ride information
    virtual void rideDetails() {
        cout << "Ride ID: " << rideID << endl;
        cout << "From: " << pickupLocation << " To: " << dropoffLocation << endl;
        cout << "Distance: " << distance << " km" << endl;
        cout << "Fare: " << fare() << endl;
    }

    // Virtual destructor for safe memory handling
    virtual ~Ride() {}
};

// Standard ride class inheriting Ride
class StandardRide : public Ride {

public:

    // Initializing standard ride details
    StandardRide(int id, string pick, string drop, double dist)
        : Ride(id, pick, drop, dist) {}

    // Overriding fare calculation for standard ride
    double fare() override {
        return distance * 8;
    }
};

// Premium ride class inheriting Ride
class PremiumRide : public Ride {

public:

    // Initializing premium ride details
    PremiumRide(int id, string pick, string drop, double dist)
        : Ride(id, pick, drop, dist) {}

    // Overriding fare calculation for premium ride
    double fare() override {
        return distance * 15;
    }
};

// Driver class to manage assigned rides
class Driver {

private:

    // Driver identification number
    int driverID;

    // Driver name
    string name;

    // Driver rating score
    double rating;

    // List of assigned rides
    vector<Ride*> assignedRides;

public:

    // Initializing driver details
    Driver(int id, string n, double r)
        : driverID(id), name(n), rating(r) {}

    // Adding ride to driver record
    void addRide(Ride* ride) {
        assignedRides.push_back(ride);
    }

    // Displaying driver information
    void getDriverInfo() {
        cout << "\nDriver ID: " << driverID << endl;
        cout << "Name: " << name << endl;
        cout << "Rating: " << rating << endl;
        cout << "Completed Rides: " << assignedRides.size() << endl;
    }
};

// Rider class to manage requested rides
class Rider {

private:

    // Rider identification number
    int riderID;

    // Rider name
    string name;

    // List of requested rides
    vector<Ride*> requestedRides;

public:

    // Initializing rider details
    Rider(int id, string n)
        : riderID(id), name(n) {}

    // Storing ride request
    void requestRide(Ride* ride) {
        requestedRides.push_back(ride);
    }

    // Displaying ride history
    void viewRides() {
        cout << "\nRider ID: " << riderID << " | Name: " << name << endl;
        for (auto r : requestedRides) {
            r->rideDetails();
        }
    }
};

// Main function demonstrating polymorphism
int main() {

    // Creating list of ride pointers for polymorphism
    vector<Ride*> rides;

    // Creating different ride objects
    rides.push_back(new StandardRide(101, "A", "B", 10));
    rides.push_back(new PremiumRide(102, "C", "D", 8));
    rides.push_back(new StandardRide(103, "E", "F", 15));

    // Displaying ride details
    cout << "Ride Details (Polymorphism)\n";
    for (auto r : rides) {
        r->rideDetails();
    }

    // Creating driver object
    Driver driver1(1, "John", 4.8);

    // Assigning rides to driver
    driver1.addRide(rides[0]);
    driver1.addRide(rides[1]);

    // Displaying driver details
    driver1.getDriverInfo();

    // Creating rider object
    Rider rider1(201, "Alice");

    // Adding ride requests
    rider1.requestRide(rides[0]);
    rider1.requestRide(rides[2]);

    // Displaying rider history
    rider1.viewRides();

    return 0;
}