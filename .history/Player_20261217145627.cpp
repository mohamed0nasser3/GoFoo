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

#include "Player.h"
#include "Team.h"


Player::Player() : User(), position(PlayerPosition::GOALKEEPER), currentTeam(nullptr), matchesBooked(0) {}

Player::Player(int id, const string& name, const string& area, PlayerPosition position)
    : User(id, name, area), position(position), currentTeam(nullptr), matchesBooked(0) {}

void Player::displayInfo() const 
{
    cout << "User ID:" << userId << endl;
    cout << "Name: " << name << endl;
    cout << "Area: " << area << endl;
    cout << "Role: " << getRole() << endl;

    //Convert the Player's position into readable text
    std::cout << "Position: ";

    switch (position) {
        case PlayerPosition::GOALKEEPER:
            std::cout << "Goalkeeper";
            break;

        case PlayerPosition::DEFENDER:
            std::cout << "Defender";
            break;

        case PlayerPosition::MIDFIELDER:
            std::cout << "Midfielder";
            break;

        case PlayerPosition::FORWARD:
            std::cout << "Forward";
            break;
    }


    cout << endl;

        // Display the team name if the player belongs to a team
        if (hasTeam()) {
            std::cout << "Team: " << currentTeam->getTeamName() << '\n'; 
        }
        else {
            std::cout << "Team: No team\n";
        }

        std::cout << "Matches Booked: " << matchesBooked << '\n';
}

// ------------------------------------------
// Get Player Role
// ------------------------------------------
string Player::getRole() const
{
    return "Player";
}

// ------------------------------------------
// Check if Player Belongs to a Team
// ------------------------------------------
bool Player::hasTeam() const {
    return currentTeam != nullptr;
}

// ------------------------------------------
// Join a Team
// ------------------------------------------
void Player::joinTeam(Team* team)
{
    if(currentTeam == nullptr && team != nullptr)
        currentTeam = team;
}

// ------------------------------------------
// Leave Current Team
// ------------------------------------------
void Player::leaveTeam()
{
    currentTeam = nullptr;
}

void Player::addMatch()
{
    matchesBooked++;
}

bool Player::canBookPitch() const
{
    return false;
}

PlayerPosition Player::getPosition() const
{
    return position;
}

Team* Player::getCurrentTeam() const
{
    return currentTeam;
}

int Player::getMatchesBooked() const
{
    return matchesBooked;
}

void Player::setPosition(PlayerPosition position)
{
     this->position = position;
}

void Player::removeMatch()
{
    if (matchesBooked > 0)
        matchesBooked--;
}