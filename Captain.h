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

#ifndef CAPTAIN_H
#define CAPTAIN_H

#include "Player.h"
#include <iostream>

using namespace std;

class Captain : public Player
{
    private:
        int bookingsMade;

    public:
        Captain();
        Captain(int userId, const std::string& name, const std::string& area, PlayerPosition position);

        Captain(const Player& p);

        void displayInfo() const override;

        string getRole() const override;
        
        bool canBookPitch() const override;

        void addBookingMade();

        //void setBookingsMade(int bookings);
        int getBookingsMade() const;
};

#endif // CAPTAIN_H