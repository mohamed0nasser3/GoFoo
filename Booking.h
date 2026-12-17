/* 
 * ====================================================================
 *  CS211 / SCS213 - C++ OOP Term Project - Version 2: GoFoo
 *  Team Members (Full Name - ID):
 *    1. [Mohamed Nasser Mahmoud ] ->     [78250244]
 *    2. [Omar Abdel Hakim Mustafa] ->    [78250162]
 *    3. [Eyad Sodod Nabil]    ->         [78250011]
 *    4. [Mohammed Ibrahim Mohammed] ->   [78250205]
 *    5. [Mohamed Ahmed Abdel Maqsoud] -> [78250206]
 * ====================================================================
*/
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
    TimeSlot slot;
    BookingStatus status;

    static int totalBookings;

public:
    Booking();
    Booking(int bookingId, Team* team, Pitch* pitch, const TimeSlot& slot);

    int getBookingId() const;
    Team* getTeam() const;
    Pitch* getPitch() const;
    const TimeSlot& getSlot() const;
    BookingStatus getStatus() const;
    static int getTotalBookings();

    double calculateTotalCost() const;
    double calculateCostPerPlayer() const;
    void cancel();

    bool operator==(const Booking& other) const;
    bool operator>(const Booking& other) const;
    friend ostream& operator<<(ostream& os, const Booking& booking);
};

#endif 
