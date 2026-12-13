#include "GoFooSystem.h"

#include <iostream>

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
    int value;
    string line;

    while (true) {
        cout << message;
        getline(cin, line);

        stringstream input(line);

        if (input >> value && !(input >> ws).eof()) {
            cout << "Please enter a valid number.\n";
            continue;
        }

        if (input.fail() || value < minValue || value > maxValue) {
            cout << "Invalid choice. Try again.\n";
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

    Captain* captain = dynamic_cast<Captain*>(player, maxSize);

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

    if (!captain->hasTeam()) 
    {
        captain->joinTeam(newTeam);
    }

    teams[teamCount] = newTeam;

    teamCount++;
    nextTeamId++;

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