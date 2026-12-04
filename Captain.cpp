#include "Captain.h"

Captain::Captain():Player(), bookingsMade(0)
{

}
Captain::Captain(int id, const string& name, const string& area, PlayerPosition position): Player(id, name, area, position),bookingsMade(0)
{

}

Captain::Captain(const Player& player) : Player(player), bookingsMade(0)
{

}

// ------------------------------------------
// Display Captain Information
// ------------------------------------------

void Captain::displayInfo() const 
{
    Player::displayInfo();
    cout << "Bookings Made: " << bookingsMade << endl;
}

// ------------------------------------------
// Get Captain Role
// ------------------------------------------
string Captain::getRole() const
{
    return "Captain";
}

// ------------------------------------------
// Check Pitch Booking Permission
// ------------------------------------------
bool Captain::canBookPitch() const 
{
    return true;
}

// ------------------------------------------
// Increase Bookings Made
// ------------------------------------------
void Captain::addBookingMade()
{
    bookingsMade++;
}

// ------------------------------------------
// Get Bookings Made
// ------------------------------------------
int Captain::getBookingsMade() const
{
    return bookingsMade;
}