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

#ifndef PLAYER_H
#define PLAYER_H

#include <iostream>
#include "User.h"
#include "Enums.h"

using namespace std;



class Team; // Forward declaration of Team class


class Player : public User
{
    private :
        // The player's position on the football pitch
        PlayerPosition position;

        // nullptr means the player is not a member of any team.
        Team* currentTeam; // Pointer to the Team class

        // Number of matches booked by this player
        int matchesBooked;

    public:
        Player();
        Player(int id, const string& name, const string& area, PlayerPosition position);

        void displayInfo() const override;
        string getRole() const override;

        // Returns true if the player belongs to a team, otherwise false
        bool hasTeam() const;

        // Adds the player to the specified team
        void joinTeam(Team* team);

        // Removes the player from their current team
        void leaveTeam();

        // Increases the number of matches booked by one
        void addMatch();

        virtual bool canBookPitch() const;

        PlayerPosition getPosition() const;
        Team* getCurrentTeam() const;
        int getMatchesBooked() const;
        
        void setPosition(PlayerPosition position);

        void removeMatch();
};

#endif // PLAYER_H