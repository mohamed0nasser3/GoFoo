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