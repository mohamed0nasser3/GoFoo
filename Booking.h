#ifndef BOOKING_H
#define BOOKING_H

#include <iostream>
#include <string>
#include "Enums.h"
#include "TimeSlot.h"

using namespace std;

class Team;
class Pitch;

class Booking {
private:
    int bookingId;
    Team* team;
    Pitch* pitch;
    TimeSlot timeSlot;
    BookingStatus status;
    double totalCost;
    double costPerPlayer;

public:

    Booking();
    Booking(int id, Team* team, Pitch* pitch, const TimeSlot& slot);

    // Getters
    int getBookingId() const;
    Team* getTeam() const;
    Pitch* getPitch() const;
    TimeSlot getTimeSlot() const;
    BookingStatus getStatus() const;
    double getTotalCost() const;
    double getCostPerPlayer() const;

    // Booking Logic
    void calculateCosts();
    bool cancelBooking();
    bool isConfirmed() const;

    // Operators
    bool operator==(const Booking& other) const;
    bool operator>(const Booking& other) const;
    friend ostream& operator<<(ostream& os, const Booking& booking);
};

#endif
