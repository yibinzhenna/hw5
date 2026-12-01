/*
 * STUDENT CODE - EDIT THIS FILE
 * Keep the class name and required interface.
 * Otherwise, add or change any data members or
 * member functions.
 */

#pragma once

#include <queue>
#include <vector>

#include "mothership.h"
#include "seafloor_survey.h"

// #include "examples/robot_selector.h" // EXAMPLE

class Search
{
public:
  explicit Search(Mothership &mothership); // REQUIRED

  SearchResult findShipwreck(); // REQUIRED

private:
  Mothership &mothership; // REQUIRED

  SeafloorSurvey seafloorSurvey; // OPTIONAL

  // int robotsExplored = 0; // EXAMPLE
  // RobotSelector robotSelector; // EXAMPLE

  // bool isReachable(int robot) const; // EXAMPLE

  static constexpr int SURVEY_STRIDE = 3;
  static constexpr int SURVEY_CHUNK = 3000;
  static constexpr int HOT_WINDOW = 1000;
  static constexpr int HOT_COUNT = 5;
  static constexpr int COLD_WINDOW = 1500;
  static constexpr int COLD_COUNT = 2;
  static constexpr int CONFIRM_COUNT = 20;
  static constexpr int PEAK_WINDOW = 3000;
  static constexpr int ABSENT_COUNT = 3;

  struct SurveyEntry {
    int position;
    int robot;
  };

  struct ShallowestFirst {
    bool operator()(const SurveyEntry &a, const SurveyEntry &b) const {
      if(a.position != b.position) return   a.position > b.position;
      return a.robot > b.robot;
    }
  };

  int robotCount = 0;
  std::vector<int> reachLimit;
  std::vector<int> clearedUpTo;
  std::priority_queue<SurveyEntry, std::vector<SurveyEntry>, ShallowestFirst> survey;

  bool wreckFound = false;
  Location wreck{};

  bool isExhausted(int robot) const;
  int position(int robot) const;
  int countDebris(int robot, int lo, int hi) const;
  bool isHot(int robot) const;
  bool isCold(int robot) const;

  bool driveStep(int robot, int maxSegments);
  bool sweepSpan(int robot, int hi, int peak, bool allowEarlyExit, bool &inCluster);
  bool investigate(int robot);
  void fillSurvey(bool everyRobot);
};

