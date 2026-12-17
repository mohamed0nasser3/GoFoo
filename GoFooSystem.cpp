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

#include "GoFooSystem.h"

#include <iostream>
#include <sstream>

#include "User.h"
#include "Player.h"
#include "Captain.h"
#include "Pitch.h"
#include "Team.h"
#include "Booking.h"
#include "TimeSlot.h"

// Reads an integer and checks that it is within the required range.
int readInt(const string& message, int minValue, int maxValue)
{
    string line;
    int value;

    while (true) {
        cout << message;

        if (!getline(cin, line)) {
            return minValue;
        }

        stringstream input(line);

        if (!(input >> value)) {
            cout << "Please enter a valid integer.\n";
            continue;
        }

        input >> ws;

        if (!input.eof()) {
            cout << "Please enter only an integer.\n";
            continue;
        }

        if (value < minValue || value > maxValue) {
            cout << "Number must be between " << minValue
                 << " and " << maxValue << ".\n";
            continue;
        }

        return value;
    }
}

// Reads text that may contain spaces.
string readText(const string& message)
{
    string value;

    while (true) {
        cout << message;
        getline(cin, value);

        if (!value.empty()) {
            return value;
        }

        cout << "This field cannot be empty.\n";
    }
}

// Displays information about a user (Player or Captain)
void displayUser(const User* user) {
    if (user != nullptr) {
        user->displayInfo();
    }
}

GoFooSystem::GoFooSystem()
{
    players = new Player*[100];
    pitches = new Pitch*[50];
    teams = new Team*[100];
    bookings = new Booking*[300];

    playerCount = 0;
    pitchCount = 0;
    teamCount = 0;
    bookingCount = 0;

    nextPlayerId = 1;
    nextPitchId = 1;
    nextTeamId = 1;
    nextBookingId = 1; 

    // Add four sample pitches.
    pitches[pitchCount++] =
        new Pitch(nextPitchId++, "Dream Stadium", "Cairo",
                  PitchSize::FIVE, 300);

    pitches[pitchCount++] =
        new Pitch(nextPitchId++, "Champions Field", "Giza",
                  PitchSize::SEVEN, 500);

    pitches[pitchCount++] =
        new Pitch(nextPitchId++, "Victory Arena", "Helwan",
                  PitchSize::ELEVEN, 800);

    pitches[pitchCount++] =
        new Pitch(nextPitchId++, "Football Zone", "Maadi",
                  PitchSize::FIVE, 350);
}

GoFooSystem::~GoFooSystem()
{
 
    for (int i = 0; i < bookingCount; ++i) {
        delete bookings[i];
    }
    delete[] bookings;

    for (int i = 0; i < teamCount; ++i) {
        delete teams[i];
    }
    delete[] teams;

    for (int i = 0; i < playerCount; ++i) {
        delete players[i];
    }
    delete[] players;

    for (int i = 0; i < pitchCount; ++i) {
        delete pitches[i];
    }
    delete[] pitches;
}

// Finds a player by ID.
Player* GoFooSystem::findPlayer(int id) const
{
    for (int i = 0; i < playerCount; ++i) {
        if (players[i]->getUserId() == id) {
            return players[i];
        }
    }
    return nullptr;
}

// Finds a pitch by ID.
Pitch* GoFooSystem::findPitch(int id) const 
{
    for(int i = 0; i < pitchCount; ++i) {
        if(pitches[i]->getPitchId() == id) {
            return pitches[i];
        }
    }
    return nullptr;
}

// Finds a team by ID.
Team* GoFooSystem::findTeam(int id) const {

    for (int i = 0; i < teamCount; i++) {
        if (teams[i]->getTeamId() == id) {
            return teams[i];
        }
    }

    return nullptr;
}

// Finds a booking by ID.
Booking* GoFooSystem::findBooking(int id) const {

    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i]->getBookingId() == id) {
            return bookings[i];
        }
    }

    return nullptr;
}

// Registers a new Player or Captain
Player* GoFooSystem::registerPlayer(const string& name, const string& area, PlayerPosition position, bool isCaptain)
{
    if (playerCount >= 100) {
        cout << "Maximum number of players reached." << endl;
        return nullptr;
    }

    Player* newPlayer = nullptr;

    if (isCaptain) {
        newPlayer = new Captain(nextPlayerId++, name, area, position);
    }
    else {
        newPlayer = new Player(nextPlayerId++, name, area, position);
    }

    players[playerCount++] = newPlayer; 

    cout << "Player registered successfully.\n";
    cout << "Player ID: " << newPlayer->getUserId() << "\n";

    return newPlayer;
}

bool GoFooSystem::createTeam(int captainId, const string& teamName, int maxSize)
{
    if (teamCount >= 100) {
        cout << "Team storage is full.\n";
        return false;
    }

    Player* player = findPlayer(captainId);

    if (player == nullptr) 
    {
        cout << "Player not found.\n";
        return false;
    }

    Captain* captain = dynamic_cast<Captain*>(player);

    if (captain == nullptr) 
    {
        cout << "Only a Captain can create a team.\n";
        return false;
    }

    if (captain->hasTeam()) {
        cout << "This Captain already belongs to a team.\n";
        return false;
    }

    if (maxSize < 5 || maxSize > 11) {
        cout << "Team size must be between 5 and 11.\n";
        return false;
    }

    Team* newTeam = new Team(nextTeamId++, teamName, captain, maxSize);

    teams[teamCount] = newTeam;

    teamCount++;

    cout << "Team created successfully.\n";
    cout << "Team ID: " << newTeam->getTeamId() << "\n";

    return true;
}

// Adds a player to an existing team.
bool GoFooSystem::joinTeam(int playerId, int teamId) {

    Player* player = findPlayer(playerId);
    Team* team = findTeam(teamId);

    if (player == nullptr || team == nullptr) {
        cout << "Player or team not found.\n";
        return false;
    }

    if (player->hasTeam()) {
        cout << "This player already belongs to a team.\n";
        return false;
    }

    if (team->isFull()) {
        cout << "This team is full.\n";
        return false;
    }

    if (team->isMember(player)) {
        cout << "This player is already a team member.\n";
        return false;
    }

    // The overloaded operator adds the player to the team.
    *team += player;

    if (team->isMember(player)) {
        cout << "Player joined the team successfully.\n";
        return true;
    }

    return false;
}

bool GoFooSystem::leaveTeam(int playerId)
{
    Player* player = findPlayer(playerId);

    if (player == nullptr) {
        cout << "Player not found.\n";
        return false;
    }

    if (!player->hasTeam()) {
        cout << "This player does not belong to any team.\n";
        return false;
    }

    Team* team = player->getCurrentTeam();

    if (team->getCaptain() == player) {
        cout << "The Captain cannot leave the team.\n";
        return false;
    }

    *team -= player;

    if (!team->isMember(player)) {
        cout << "Player left the team successfully.\n";
        return true;
    }

    return false;
}

// Checks whether a pitch and time slot are available.
bool GoFooSystem::isSlotAvailable(const Pitch* pitch, const TimeSlot& slot) const
{
    if (pitch == nullptr || !slot.isValid()) {
        return false;
    }

    for (int i = 0; i < bookingCount; i++) {

        if (bookings[i]->getStatus() == BookingStatus::CONFIRMED &&
            bookings[i]->getPitch() == pitch &&
            bookings[i]->getSlot() == slot) {

            return false;
        }
    }

    return true;
}

// Books a pitch for a Captain's team.
bool GoFooSystem::bookHour(int captainId,int pitchId,const TimeSlot& slot) 
{
    if (bookingCount >= 300) {
        cout << "Booking storage is full.\n";
        return false;
    }

    Player* player = findPlayer(captainId);
    Pitch* pitch = findPitch(pitchId);

    if (player == nullptr || pitch == nullptr) {
        cout << "Captain or pitch not found.\n";
        return false;
    }

    // Only a Captain can book a pitch.
    if (!player->canBookPitch()) {
        cout << "Only a Captain can book a pitch.\n";
        return false;
    }

    Team* team = player->getCurrentTeam();

    if (team == nullptr || team->getCaptain() != player) {
        cout << "This player is not the Captain of a team.\n";
        return false;
    }

    if (team->getMemberCount() < 2) {
        cout << "The team needs at least 2 members to book.\n";
        return false;
    }

    if (!slot.isValid()) {
        cout << "Invalid day or hour.\n";
        return false;
    }

    if (!isSlotAvailable(pitch, slot)) {
        cout << "This pitch is already booked at that time.\n";
        return false;
    }

    // Create and store the new booking.
    Booking* newBooking = new Booking(nextBookingId, team, pitch, slot);

    bookings[bookingCount] = newBooking;

    bookingCount++;
    nextBookingId++;

    // Update the Captain's booking count.
    Captain* captain = static_cast<Captain*>(player);
    captain->addBookingMade();

    // Update the number of matches booked for every team member.
    for (int i = 0; i < team->getMemberCount(); i++) {
        Player* member = team->getMember(i);

        if (member != nullptr) {
            member->addMatch();
        }
    }

    cout << "Booking created successfully.\n";
    cout << *newBooking;

    return true;
}

bool GoFooSystem::cancelBooking(int captainId, int bookingId) {

    Player* player = findPlayer(captainId);
    Booking* booking = findBooking(bookingId);

    if (player == nullptr || booking == nullptr) {
        cout << "Captain or booking not found.\n";
        return false;
    }

    if (!player->canBookPitch()) {
        cout << "Only a Captain can cancel a booking.\n";
        return false;
    }

    if (booking->getStatus() != BookingStatus::CONFIRMED) {
        cout << "This booking is already cancelled.\n";
        return false;
    }

    Team* team = booking->getTeam();

    if (team == nullptr || team->getCaptain() != player) {
        cout << "Only the Captain of this team can cancel it.\n";
        return false;
    }

    booking->cancel();

    for (int i = 0; i < team->getMemberCount(); i++)
    {
        Player* member = team->getMember(i);

        if (member != nullptr)
            member->removeMatch();
    }

    cout << "Booking cancelled successfully.\n";

    return true;
}

// Displays all available pitches.
void GoFooSystem::viewPitches() const 
{
    if (pitchCount == 0) {
        cout << "No pitches available.\n";
        return;
    }

    for (int i = 0; i < pitchCount; i++) {
        pitches[i]->displayPitch();
    }
}

// Displays all teams.
void GoFooSystem::viewAllTeams() const {

    if (teamCount == 0) {
        cout << "No teams found.\n";
        return;
    }

    for (int i = 0; i < teamCount; i++) {
        cout << *teams[i] << "\n";
    }
}

// Displays all bookings.
void GoFooSystem::viewBookings() const {

    if (bookingCount == 0) {
        cout << "No bookings found.\n";
        return;
    }

    for (int i = 0; i < bookingCount; i++) {
        cout << *bookings[i] << "\n";
    }
}

// Displays all users using polymorphism through User pointers.
void GoFooSystem::displayAllUsers() const {

    if (playerCount == 0) {
        cout << "No users registered.\n";
        return;
    }

    for (int i = 0; i < playerCount; i++) {
        const User* user = players[i];
        displayUser(user);
        cout << "-------------------------\n";
    }
}

// Runs the main menu of the GoFoo system.
void GoFooSystem::run()
{
    int choice;

    do {
        cout << "\n========== GoFoo System ==========\n";
        cout << "1. Register Player\n";
        cout << "2. Create a Team\n";
        cout << "3. Join a Team\n";
        cout << "4. Leave a Team\n";
        cout << "5. Book a Football Hour\n";
        cout << "6. Cancel a Booking\n";
        cout << "7. View Pitches\n";
        cout << "8. View All Teams\n";
        cout << "9. View Bookings\n";
        cout << "10. View All Players\n";
        cout << "11. Exit\n";
        cout << "==================================\n";

        choice = readInt("Enter your choice: ", 1, 11);

        switch (choice) {

        case 1: {
            string name = readText("Enter player name: ");
            string area = readText("Enter player area: ");

            cout << "\nChoose Player Position:\n";
            cout << "1. Goalkeeper\n";
            cout << "2. Defender\n";
            cout << "3. Midfielder\n";
            cout << "4. Forward\n";

            int positionChoice = readInt("Enter position: ", 1, 4);

            PlayerPosition position;

            switch (positionChoice) {
                case 1:
                    position = PlayerPosition::GOALKEEPER;
                    break;
                case 2:
                    position = PlayerPosition::DEFENDER;
                    break;
                case 3:
                    position = PlayerPosition::MIDFIELDER;
                    break;
                default:
                    position = PlayerPosition::FORWARD;
                    break;
            }

            cout << "\n1. Player\n";
            cout << "2. Captain\n";

            int typeChoice = readInt("Choose user type: ", 1, 2);

            registerPlayer(name, area, position, typeChoice == 2);
            break;
        }

        case 2: {
            int captainId = readInt("Enter Captain ID: ", 1, 1000000);
            string teamName = readText("Enter team name: ");
            int maxSize = readInt("Enter maximum team size (5-11): ", 5, 11);

            createTeam(captainId, teamName, maxSize);
            break;
        }

        case 3: {
            int playerId = readInt("Enter Player ID: ", 1, 1000000);
            int teamId = readInt("Enter Team ID: ", 1, 1000000);

            joinTeam(playerId, teamId);
            break;
        }

        case 4: {
            int playerId = readInt("Enter Player ID: ", 1, 1000000);

            leaveTeam(playerId);
            break;
        }

        case 5: {
            int captainId = readInt("Enter Captain ID: ", 1, 1000000);

            cout << "\nAvailable Pitches:\n";
            viewPitches();

            int pitchId = readInt("Enter Pitch ID: ", 1, 1000000);

            cout << "\nChoose Weekday:\n";
            cout << "1. Saturday\n";
            cout << "2. Sunday\n";
            cout << "3. Monday\n";
            cout << "4. Tuesday\n";
            cout << "5. Wednesday\n";
            cout << "6. Thursday\n";
            cout << "7. Friday\n";

            int dayChoice = readInt("Enter day: ", 1, 7);

            Weekday day;

            switch (dayChoice) {
                case 1: day = Weekday::SATURDAY; break;
                case 2: day = Weekday::SUNDAY; break;
                case 3: day = Weekday::MONDAY; break;
                case 4: day = Weekday::TUESDAY; break;
                case 5: day = Weekday::WEDNESDAY; break;
                case 6: day = Weekday::THURSDAY; break;
                default: day = Weekday::FRIDAY; break;
            }

            int hour = readInt("Enter hour (8-23): ", 8, 23);

            TimeSlot slot(day, hour);

            bookHour(captainId, pitchId, slot);
            break;
        }

        case 6: {
            int captainId = readInt("Enter Captain ID: ", 1, 1000000);
            int bookingId = readInt("Enter Booking ID: ", 1, 1000000);

            cancelBooking(captainId, bookingId);
            break;
        }

        case 7:
            viewPitches();
            break;

        case 8:
            viewAllTeams();
            break;

        case 9:
            viewBookings();
            break;

        case 10:
            displayAllUsers();
            break;

        case 11:
            cout << "\nThank you for using GoFoo System!\n";
            break;
        }

    } while (choice != 11);
}