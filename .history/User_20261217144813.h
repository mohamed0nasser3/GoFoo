/* 
 * ====================================================================
 *  CS211 / SCS213 - C++ OOP Term Project - Version 2: GoFoo
 *  Team Members (Full Name - ID):
 *    1. [Full Name 1] - [ID 1]
 *    2. [Full Name 2] - [ID 2]
 *    3. [Full Name 3] - [ID 3]
 *    4. [Full Name 4] - [ID 4]
 *    5. [Full Name 5] - [ID 5]
 * ====================================================================
*/

#ifndef USER_H
#define USER_H

#include <iostream>
#include<string>

using namespace std;

class User
{
    protected:

        // User ID is assigned during object creation and cannot be changed later
        // to prevent duplicate IDs and maintain system consistency.
        int userId;
        
        string name;
        string area;

        static int totalUsers;

    public:
        User();
        User(int userId, const string& name, const string& area);
        User(const User& other);

        virtual ~User();

        virtual void displayInfo() const = 0;
        virtual string getRole() const = 0;
        
        int getUserId() const;
        string getName() const;
        string getArea() const;

        void setName(const string& name);
        void setArea(const string& area);

        static int getTotalUsers();
};

#endif // USER_H