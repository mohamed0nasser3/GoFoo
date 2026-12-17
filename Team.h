#ifndef TEAM_H
#define TEAM_H

#include <string>
#include <iostream>
using namespace std;

class Captain;  
class Player;

class Team {
private:
    int teamId;
    string teamName;
    Captain* captain;    
    int maxSize;           
    Player** members;        
    int memberCount;
    int memberCapacity;     

    void grow();            

public:
    Team();
    Team(int id, const string& name, Captain* captain, int maxSize);
    Team(const Team& other);                
    Team& operator=(const Team& other);      
    ~Team();   

    bool addMember(Player* p);
    bool removeMember(Player* p);
    Team& operator+=(Player* p);             
    Team& operator-=(Player* p);             
    bool isFull() const;
    bool isMember(const Player* p) const;

    int getTeamId() const;
    string getTeamName() const;
    Captain* getCaptain() const;
    int getMaxSize() const;
    int getMemberCount() const;
    int getMemberCapacity() const;
    Player* getMember(int index) const;     
    void setTeamName(const string& n);

    friend ostream& operator<<(ostream& os, const Team& t);
};

#endif

 