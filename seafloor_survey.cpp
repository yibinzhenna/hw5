/*
 * STUDENT CODE - OPTIONAL - EDIT, REPLACE, OR DELETE
 */

#include "seafloor_survey.h"

#include <algorithm>

void SeafloorSurvey::recordDebris(Location location)
{
  if (location.robot < 0 || location.robot >= robotCount) {
    return;
  }
  std::vector<int> &path = debrisByRobot[location.robot];

  if (path.empty() || path.back() < location.segment) {
    path.push_back(location.segment);
    return;
  }

  auto it = std::lower_bound(path.begin(), path.end(), location.segment);
  if (it == path.end() || *it != location.segment) {
    path.insert(it, location.segment);
  }
}

int SeafloorSurvey::getSignalStrength(Location location) const
{
  if (location.robot < 0 || location.robot >= robotCount) {
    return 0;
  }
  const int lo = location.segment - SIGNAL_RANGE;
  const int hi = location.segment + SIGNAL_RANGE;

  const int self = location.robot;
  const int left = leftOf(self);
  const int right = rightOf(self);

  int signal = countInRange(self, lo, hi);
  if (left != self){
    signal += countInRange(left, lo, hi);
  }
  if (right != self && right != left) {
    signal += countInRange(right, lo, hi);
  }
  return signal;
}

/* EXAMPLE
bool SeafloorSurvey::hasDebris() const
{
  return !debrisLocations.empty();
}
*/

void SeafloorSurvey::setRobotCount(int count) {
  robotCount = count > 0 ? count : 0;
  debrisByRobot.assign(robotCount, {});
}

int SeafloorSurvey::countInRange(int robot, int lo, int hi) const {
  const std::vector<int> &path = debrisByRobot[robot];
  auto first = std::lower_bound(path.begin(), path.end(), lo);
  auto last = std::upper_bound(first, path.end(), hi);
  return static_cast<int>(last - first);
}

int SeafloorSurvey::nextDebrisAfter(int robot, int after) const {
  const std::vector<int> &path = debrisByRobot[robot];
  auto it = std::upper_bound(path.begin(), path.end(), after);
  return it == path.end() ? -1 : *it;
}