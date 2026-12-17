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