/*
 * STUDENT CODE - EDIT THIS FILE
 */

#include "search.h"

#include <algorithm>

Search::Search(Mothership &mothership)
    : mothership(mothership)
// , robotSelector(mothership, seafloorSurvey) /* EXAMPLE
{
  robotCount = mothership.getRobotCount();
  seafloorSurvey.setRobotCount(robotCount);
  reachLimit.assign(robotCount, TETHER_LENGTH);
  clearedUpTo.assign(robotCount, 0);

  for (const Location &abyss : mothership.getAbysses()) {
    if (abyss.robot >= 0 && abyss.robot < robotCount) {
      reachLimit[abyss.robot] = std::min(reachLimit[abyss.robot], abyss.segment - 1);
    }
  }
}

SearchResult Search::findShipwreck()
{
  if (robotCount <= 0) {
    return SearchResult{false, Location{}};
  }

  fillSurvey(false);
  bool everyRobot = false;

  while (true) {
    if(survey.empty()) {
      if(everyRobot) {
        return SearchResult{false, Location{}};

      }
      everyRobot = true;
      fillSurvey(true);
      continue;
    }
    const SurveyEntry next = survey.top();
    survey.pop();
    const int robot = next.robot;
    if(isExhausted(robot)) {
      continue;
    }
    const int turnEnd = position(robot) + SURVEY_CHUNK;
    while(!isExhausted(robot) && position(robot) < turnEnd) {
      if(driveStep(robot, turnEnd - position(robot))) {
        return SearchResult{true, wreck};
      }
      if (isHot(robot)) {
        if(investigate(robot)) {
          return SearchResult{true, wreck};
        }
        break;
      }
    }
    if (!isExhausted(robot)) {
      survey.push({position(robot), robot});
    }
  }
}

void Search::fillSurvey(bool everyRobot) {
  for(int robot = 0; robot < robotCount; ++robot) {
    const bool isSurveyor = robot % SURVEY_STRIDE == 0;
    if (isSurveyor != everyRobot && !isExhausted(robot)) {
      survey.push({position(robot), robot});
    }
  }
}

bool Search::investigate(int robot) {
  const int lo = std::max(1, position(robot) - HOT_WINDOW);
  while (!isExhausted(robot) && !isCold(robot)) {
    if(driveStep(robot, MAX_SEGMENTS_PER_DRIVE)) {
      return true;
    }
  }
  const int hi = position(robot);
  clearedUpTo[robot] = hi;

  const int total = countDebris(robot, lo, hi);
  if(total < CONFIRM_COUNT) {
    return false;
  }

  int peak = lo;
  {
    int seen = 0;
    int target = total / 2;
    int segment = lo - 1;
    while (seen <= target) {
      segment = seafloorSurvey.nextDebrisAfter(robot, segment);
      ++seen;
    }
    peak = segment;
  }

  int first = seafloorSurvey.rightOf(robot);
  int second = seafloorSurvey.leftOf(robot);
  if (position(second) > position(first)) {
    std::swap(first, second);
  }

  bool inCluster = false;
  if (first != robot && sweepSpan(first, hi, peak, true, inCluster)) {
    return true;
  }
  if (!inCluster && second != robot && second != first) {
    bool unused = false;
    if (sweepSpan(second, hi, peak, false, unused)) {
      return true;
    }
  }
  return false;
}

bool Search::sweepSpan(int robot, int hi, int peak, bool allowEarlyExit, bool &inCluster) {
  inCluster = true;
  const int checkPoint = peak + PEAK_WINDOW / 3;
  while (!isExhausted(robot)) {
    const int pos = position(robot);
    if (pos >= hi  && isCold(robot)) {
      break;
    }
    if(allowEarlyExit && pos >= checkPoint && countDebris(robot, peak - 2 * PEAK_WINDOW / 3, checkPoint) <= ABSENT_COUNT) {
      inCluster = false;
      break;
    }
    const int stop = allowEarlyExit && pos < checkPoint ? checkPoint : TETHER_LENGTH;
    if (driveStep(robot, stop - pos)) {
      return true;
    }
  }
  clearedUpTo[robot] = std::max(clearedUpTo[robot], position(robot));
  return false;
}

bool Search::driveStep(int robot, int maxSegments) {
  if(mothership.getActiveRobot() != robot) {
    mothership.switchToRobot(robot);
  }
  const int pos = position(robot);
  const int step = std::min({MAX_SEGMENTS_PER_DRIVE, maxSegments, reachLimit[robot] - pos});
  if (step <= 0) {
    return false;
  }
  const DriveResult result = mothership.driveActiveRobot(step);
  const int newPos = position(robot);
  if (result.reason == DriveStopReason::ShipwreckFound) {
    wreckFound = true;
    wreck = Location{robot, newPos};
    return true;
  }
  if (result.reason == DriveStopReason::DebrisFound) {
    seafloorSurvey.recordDebris({robot, newPos});
  }
  return false;
}

bool Search::isExhausted(int robot) const {
  return position(robot) >= reachLimit[robot];
}

int Search::position(int robot) const {
  return mothership.getRobotPosition(robot);
}

int Search::countDebris(int robot, int lo, int hi) const {
  if (hi < lo) {
    return 0;
  }
  int count = 0;
  int segment = seafloorSurvey.nextDebrisAfter(robot, lo - 1);
  while (segment >= 0 && segment <= hi) {
    ++count;
    segment = seafloorSurvey.nextDebrisAfter(robot, segment);
  }
  return count;
}

bool Search::isHot(int robot) const {
  const int pos = position(robot);
  const int lo = std::max(pos - HOT_WINDOW, clearedUpTo[robot] + 1);
  return countDebris(robot, lo, pos) >= HOT_COUNT;
}

bool Search::isCold(int robot) const {
  const int pos = position(robot);
  return countDebris(robot, pos - COLD_WINDOW, pos) <= COLD_COUNT;
}