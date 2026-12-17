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
#include "Team.h"
#include "Player.h"
#include "Captain.h"
using namespace std;

Team::Team()
    : teamId(0), teamName(""), captain(nullptr), maxSize(5), members(nullptr),
      memberCount(0), memberCapacity(2) {
    members = new Player*[memberCapacity];
}

Team::Team(int id, const string& name, Captain* cap, int max)
    : teamId(id), teamName(name), captain(cap), maxSize(max), members(nullptr),
      memberCount(0), memberCapacity(2) {
    members = new Player*[memberCapacity];
    if (captain != nullptr) addMember(captain);
}

Team::Team(const Team& other)
    : teamId(other.teamId), teamName(other.teamName), captain(other.captain),
      maxSize(other.maxSize), members(nullptr), memberCount(other.memberCount),
      memberCapacity(other.memberCapacity) {
    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCount; i++) members[i] = other.members[i];
}

Team& Team::operator=(const Team& other) {
    if (this == &other) return *this;
    Player** newMembers = new Player*[other.memberCapacity];
    for (int i = 0; i < other.memberCount; i++) newMembers[i] = other.members[i];
    delete[] members;
    members = newMembers;
    teamId = other.teamId;
    teamName = other.teamName;
    captain = other.captain;
    maxSize = other.maxSize;
    memberCount = other.memberCount;
    memberCapacity = other.memberCapacity;
    return *this;
}

Team::~Team() { delete[] members; }

void Team::grow() {
    int newCapacity = memberCapacity * 2;
    Player** bigger = new Player*[newCapacity];
    for (int i = 0; i < memberCount; i++) bigger[i] = members[i];
    delete[] members;
    members = bigger;
    memberCapacity = newCapacity;
}

bool Team::addMember(Player* p)
{
    if (p == nullptr || isFull() || isMember(p) || p->hasTeam())
        return false;

    if (memberCount == memberCapacity)
        grow();

    members[memberCount++] = p;
    p->joinTeam(this);

    return true;
}

bool Team::removeMember(Player* p)
{
    if (p == nullptr || !isMember(p))
        return false;

    if (p == captain)
        return false;

    int index = 0;

    while (members[index] != p)
        index++;

    for (int i = index; i < memberCount - 1; i++)
        members[i] = members[i + 1];

    memberCount--;

    p->leaveTeam();

    return true;
}

Team& Team::operator+=(Player* p)
{
    addMember(p);
    return *this;
}

Team& Team::operator-=(Player* p)
{
    removeMember(p);
    return *this;
}

bool Team::isFull() const { return memberCount >= maxSize; }

bool Team::isMember(const Player* p) const {
    for (int i = 0; i < memberCount; i++)
        if (members[i] == p) return true;
    return false;
}

int Team::getTeamId() const { return teamId; }
string Team::getTeamName() const { return teamName; }
Captain* Team::getCaptain() const { return captain; }
int Team::getMaxSize() const { return maxSize; }
int Team::getMemberCount() const { return memberCount; }
int Team::getMemberCapacity() const { return memberCapacity; }
Player* Team::getMember(int index) const {
    if (index < 0 || index >= memberCount) return nullptr;
    return members[index];
}
void Team::setTeamName(const string& n) { teamName = n; }

ostream& operator<<(ostream& os, const Team& t) {
    os << "Team " << t.teamId << " | " << t.teamName
       << " | Captain: " << (t.captain ? t.captain->getName() : "None")
       << " | Members: " << t.memberCount << "/" << t.maxSize << " | ";
    for (int i = 0; i < t.memberCount; i++) {
        if (i > 0) os << ", ";
        os << t.members[i]->getName();
    }
    return os;
}

