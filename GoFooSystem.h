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

#ifndef GOFOOSYSTEM_H
#define GOFOOSYSTEM_H

#include <string>

using namespace std;

class Player;
class Pitch;
class Team;
class Booking;
class User;
class Captain;
class TimeSlot;
enum class PlayerPosition;

class GoFooSystem 
{
    private:
        Player** players;
        Pitch** pitches;
        Team** teams;
        Booking** bookings;

        int playerCount;
        int pitchCount;
        int teamCount;
        int bookingCount;

        int nextPlayerId;
        int nextPitchId;
        int nextTeamId;
        int nextBookingId;

    public:
        GoFooSystem();
        ~GoFooSystem();

        Player* findPlayer(int id) const;
        Pitch* findPitch(int id) const;
        Team* findTeam(int id) const;
        Booking* findBooking(int id) const;

        // Registers a new Player or Captain
        Player* registerPlayer(const string& name, const string& area, PlayerPosition position, bool isCaptain);

        // Adds a player to a team
        bool createTeam(int captainId, const string& teamName, int maxSize);

        // Adds a player to a team
        bool joinTeam(int playerId, int teamId);

        // Removes a player from their team
        bool leaveTeam(int playerId);

        // Books a football pitch for one hour
        bool bookHour(int captainId, int pitchId, const TimeSlot& slot);

        // Cancels an existing booking
        bool cancelBooking(int captainId, int bookingId);

        // Checks whether a pitch and time slot are available
        bool isSlotAvailable(const Pitch* pitch, const TimeSlot& slot) const;

        // Displays all available pitches
        void viewPitches() const;

        // Displays all teams
        void viewAllTeams() const;

        // Displays all bookings
        void viewBookings() const;

        // Displays all users using polymorphism
        void displayAllUsers() const;

        // Runs the main menu.
        void run();
};
#endif