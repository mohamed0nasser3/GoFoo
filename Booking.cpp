#include "Booking.h"
#include "Team.h"
#include "Pitch.h"
#include "Player.h"
#include "Captain.h"
#include <iomanip>

using namespace std;

Booking::Booking()
    : bookingId(0), team(nullptr), pitch(nullptr), timeSlot(),
      status(BookingStatus::CONFIRMED), totalCost(0.0), costPerPlayer(0.0) {}

Booking::Booking(int id, Team* team, Pitch* pitch, const TimeSlot& slot)
    : bookingId(id), team(team), pitch(pitch), timeSlot(slot),
      status(BookingStatus::CONFIRMED), totalCost(0.0), costPerPlayer(0.0) {
    calculateCosts();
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

TimeSlot Booking::getTimeSlot() const {
    return timeSlot;
}

BookingStatus Booking::getStatus() const {
    return status;
}

double Booking::getTotalCost() const {
    return totalCost;
}

double Booking::getCostPerPlayer() const {
    return costPerPlayer;
}

void Booking::calculateCosts() {
    if (pitch != nullptr && team != nullptr) {
        totalCost = pitch->getPricePerHour();
        int count = team->getMemberCount();
        if (count > 0) {
            costPerPlayer = totalCost / count;
        } else {
            costPerPlayer = 0.0;
        }
    } else {
        totalCost = 0.0;
        costPerPlayer = 0.0;
    }
}

bool Booking::cancelBooking() {
    if (status == BookingStatus::CANCELLED) {
        return false;
    }
    status = BookingStatus::CANCELLED;
    return true;
}

bool Booking::isConfirmed() const {
    return status == BookingStatus::CONFIRMED;
}

bool Booking::operator==(const Booking& other) const {
    if (this->pitch == nullptr || other.pitch == nullptr) {
        return false;
    }
    return (this->pitch->getPitchId() == other.pitch->getPitchId()) &&
           (this->timeSlot == other.timeSlot);
}

bool Booking::operator>(const Booking& other) const {
    return this->totalCost > other.totalCost;
}

ostream& operator<<(ostream& os, const Booking& booking) {
    os << "----------------------------------------\n";
    os << "Booking ID   : " << booking.bookingId << "\n";
    os << "Status       : " << (booking.status == BookingStatus::CONFIRMED ? "CONFIRMED" : "CANCELLED") << "\n";

    if (booking.team != nullptr) {
        os << "Team         : " << booking.team->getTeamName() << "\n";
    }
    if (booking.pitch != nullptr) {
        os << "Pitch        : " << booking.pitch->getName() << " (" << booking.pitch->getArea() << ")\n";
    }

    os << "Time Slot    : " << booking.timeSlot.toString() << "\n";

    os << fixed << setprecision(2);
    os << "Total Cost   : " << booking.totalCost << " EGP\n";
    os << "Cost/Player  : " << booking.costPerPlayer << " EGP\n";
    os << "----------------------------------------\n";
    return os;
}
