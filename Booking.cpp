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
#include "Booking.h"
#include "Team.h"
#include "Pitch.h"
#include <iomanip>

using namespace std;

int Booking::totalBookings = 0;

// Default constructor
Booking::Booking() {
    bookingId = 0;
    team = nullptr;
    pitch = nullptr;
    slot = TimeSlot();
    status = BookingStatus::CONFIRMED;

    totalBookings++;
}

// Parameterized constructor
Booking::Booking(int bookingId, Team* team, Pitch* pitch, const TimeSlot& slot) {
    this->bookingId = bookingId;
    this->team = team;
    this->pitch = pitch;
    this->slot = slot;
    status = BookingStatus::CONFIRMED;

    totalBookings++;
}

int Booking::getBookingId() const {
    return bookingId;
}

Team* Booking::getTeam() const {
    return team;
}

Pitch* Booking::getPitch() const {
    return pitch;
}


const TimeSlot& Booking::getSlot() const {
    return slot;
}

BookingStatus Booking::getStatus() const {
    return status;
}

int Booking::getTotalBookings() {
    return totalBookings;
}

double Booking::calculateTotalCost() const {
    if (pitch == nullptr) {
        return 0.0;
    }
    return pitch->getPricePerHour();
}

double Booking::calculateCostPerPlayer() const {
    double total = calculateTotalCost();
    if (team == nullptr) {
        return total;
    }
    int count = team->getMemberCount();
    if (count <= 0) {
        return total;
    }
    return total / count;
}

void Booking::cancel() {
    status = BookingStatus::CANCELLED;
}

// Compares bookings by pitch and time slot
bool Booking::operator==(const Booking& other) const {
    return pitch == other.pitch && slot == other.slot;
}

bool Booking::operator>(const Booking& other) const {
    return this->calculateCostPerPlayer() > other.calculateCostPerPlayer();
}

ostream& operator<<(ostream& os, const Booking& booking) {
    double totalCost = booking.calculateTotalCost();
    double costPerPlayer = booking.calculateCostPerPlayer();

    os << "ID: " << booking.bookingId
       << " | Team: " << (booking.team != nullptr ? booking.team->getTeamName() : "None")
       << " | Pitch: " << (booking.pitch != nullptr ? booking.pitch->getName() : "None")
       << " | Slot: " << booking.slot.toString()
       << fixed << setprecision(2)
       << " | Total Cost: " << totalCost
       << " | Cost/Player: " << costPerPlayer
       << " | Status: " << (booking.status == BookingStatus::CONFIRMED ? "CONFIRMED" : "CANCELLED");
    return os;
}
