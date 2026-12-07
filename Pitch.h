#ifndef PITCH_H
#define PITCH_H

#include <string>
#include "Enums.h"
using namespace std;


class Pitch{
private:
    int pitchId;
    string name;
    string area;
    PitchSize size;
    double pricePerHour;

public:
    Pitch();
    Pitch(int pitchId, const string& name, const string& area, PitchSize size, double pricePerHour);

    int getPitchId() const;
    string getName() const;
    string getArea() const;
    PitchSize getSize() const;
    double getPricePerHour() const;
    void setName(const string& name);
    void setArea(const string& area);
    void setSize(PitchSize size);
    void setPricePerHour(double pricePerHour);

    void displayPitch() const;
};


#endif
