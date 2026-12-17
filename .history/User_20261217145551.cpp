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

#include "User.h"

// Initialize the static member variable
int User::totalUsers = 0;

// Default constructor
User::User() 
{
    userId = 0;
    name = "";
    area = "";

    totalUsers++;
}

// Parameterized constructor
User::User(int userId, const string& name, const string& area) 
{
    this->userId = userId;
    this->name = name;
    this->area = area;

    totalUsers++;
}

// Copy constructor
User::User(const User& other)
{
    userId = other.userId;
    name = other.name;
    area = other.area;

    totalUsers++;
} 

// Destructor
User::~User() 
{
    totalUsers--;
}

// Getters
int User::getUserId() const 
{
    return userId;
}

string User::getName() const 
{
    return name;
}

string User::getArea() const 
{
    return area;
}

// Setters
void User::setName(const string& name) 
{
    this->name = name;
}

void User::setArea(const string& area) 
{
    this->area = area;
}

int User::getTotalUsers() 
{
    return totalUsers;
}