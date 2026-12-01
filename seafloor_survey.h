/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#pragma once

#include <vector>

#include "mothership.h"

class SeafloorSurvey
{
public:
  void recordDebris(Location location);
  int getSignalStrength(Location location) const;

  // bool hasDebris() const; // EXAMPLE

  void setRobotCount(int count);
  int nextDebrisAfter(int robot, int after) const;
  int leftOf(int robot) const {return (robot - 1 + robotCount) % robotCount; }
  int rightOf(int robot) const {return (robot + 1) % robotCount; }

private:
  //std::vector<Location> debrisLocations; // TOY APPROACH

  
  // int discoveriesRecorded = 0; // EXAMPLE
  std::vector<std::vector<int>> debrisByRobot;
  int robotCount = 0;
  int countInRange(int robot, int lo, int hi) const;
};
