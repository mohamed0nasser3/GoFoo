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
    delete[] members;
    teamId = other.teamId;
    teamName = other.teamName;
    captain = other.captain;
    maxSize = other.maxSize;
    memberCount = other.memberCount;
    memberCapacity = other.memberCapacity;
    members = new Player*[memberCapacity];
    for (int i = 0; i < memberCount; i++) members[i] = other.members[i];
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

bool Team::addMember(Player* p) {
    if (p == nullptr || isFull() || isMember(p)) return false;
    if (memberCount == memberCapacity) grow();
    members[memberCount++] = p;
    return true;
}

bool Team::removeMember(Player* p) {
    if (p == nullptr || !isMember(p)) return false;
    if (p == static_cast<Player*>(captain)) return false;
    int index = 0;
    while (members[index] != p) index++;
    for (int i = index; i < memberCount - 1; i++) members[i] = members[i + 1];
    memberCount--;
    return true;
}

Team& Team::operator+=(Player* p) {
    if (addMember(p)) p->joinTeam(this);
    return *this;
}

Team& Team::operator-=(Player* p) {
    if (removeMember(p)) p->leaveTeam();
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

