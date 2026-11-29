#ifndef COTTAGE_H
#define COTTAGE_H

#include "DynamicArray.h"
#include "Location.h"
#include <string>

class Cottage {
private:
    DynamicArray<Location> locations;
    int locationCount;

public:
    Cottage();
    Cottage(const Cottage& other);
    Cottage& operator=(const Cottage& other);
    ~Cottage();

    void addLocation(const Location& newLocation);
    void showLocations() const;
    void searchLocation(int index);
    bool isLocationSearched(int index) const;
    DynamicArray<std::string> getLocationNames() const;
    int getLocationCount() const;
    const Location& getLocationAt(int index) const;
    void setLocationDetails(int index, int boardPosition, char letter);
    void resetSearchedLocations();
};

#endif
