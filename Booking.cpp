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

int Booking::totalBookings = 0;

// Default constructor
Booking::Booking()
    : bookingId(0),
      team(nullptr),
      pitch(nullptr),
      slot(),
      status(BookingStatus::CONFIRMED)
{
    totalBookings++;
}

// Parameterized constructor
Booking::Booking(int bookingId, Team* team, Pitch* pitch, const TimeSlot& slot)
    : bookingId(bookingId),
      team(team),
      pitch(pitch),
      slot(slot),
      status(BookingStatus::CONFIRMED)
{
    totalBookings++;
}

// Returns the booking ID.
int Booking::getBookingId() const {
    return bookingId;
}

// Returns the team associated with this booking.
Team* Booking::getTeam() const {
    return team;
}

// Returns the pitch associated with this booking.
Pitch* Booking::getPitch() const {
    return pitch;
}

// Returns the booking time slot.
const TimeSlot& Booking::getSlot() const {
    return slot;
}

// Returns the booking status.
BookingStatus Booking::getStatus() const {
    return status;
}

// Returns the total number of created bookings.
int Booking::getTotalBookings() {
    return totalBookings;
}

// Calculates the total cost for one booked hour.
double Booking::calculateTotalCost() const {

    if (pitch == nullptr) {
        return 0.0;
    }

    return pitch->getPricePerHour();
}

// Calculates the cost for each team member.
double Booking::calculateCostPerPlayer() const {

    if (team == nullptr) {
        return 0.0;
    }

    int count = team->getMemberCount();

    if (count <= 0) {
        return 0.0;
    }

    return calculateTotalCost() / count;
}

// Cancels the booking.
void Booking::cancel() {
    status = BookingStatus::CANCELLED;
}

// Checks whether two bookings use the same pitch and time slot.
bool Booking::operator==(const Booking& other) const {

    return pitch == other.pitch && slot == other.slot;
}

// Compares bookings by cost per player.
bool Booking::operator>(const Booking& other) const {

    return calculateCostPerPlayer() >
           other.calculateCostPerPlayer();
}

// Displays booking information.
ostream& operator<<(ostream& os, const Booking& booking) {

    os << "ID: " << booking.bookingId
       << " | Team: "
       << (booking.team != nullptr ?
           booking.team->getTeamName() : "None")

       << " | Pitch: "
       << (booking.pitch != nullptr ?
           booking.pitch->getName() : "None")

       << " | Slot: " << booking.slot.toString()

       << fixed << setprecision(2)

       << " | Total Cost: "
       << booking.calculateTotalCost()

       << " | Cost/Player: "
       << booking.calculateCostPerPlayer()

       << " | Status: "
       << bookingStatusToString(booking.status);

    return os;
}
