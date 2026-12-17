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