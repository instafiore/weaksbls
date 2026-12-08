#pragma once
#include <unordered_map>
#include <iostream>
#include <vector>
#include <string>
#include <regex>
#include <stdexcept>
#include <limits>
#include <filesystem>

#define NOOP (void(0))

namespace CONSTANTS {
const int32_t NONE32 = std::numeric_limits<int32_t>::max();
const int32_t INFPlus32 = std::numeric_limits<int32_t>::max();
const int32_t INFMinus32 = std::numeric_limits<int32_t>::min();
const int64_t NONE64 = std::numeric_limits<int64_t>::max();
const int64_t INFPlus64 = std::numeric_limits<int64_t>::max();
const int64_t INFMinus64 = std::numeric_limits<int64_t>::min();
const std::string INFSTR = "inf";
const int SAT_CODE = 10;
const int UNSAT_CODE = 20;
const int OPTIMUM_CODE = 30;
const int OPTIMUM_UNKOWN_CODE = 29;
const int UNKOWN_CODE = 28;
const int ERROR_CODE = 1;
const int NOERROR_CODE = 0;
inline int EXIT_CODE = NOERROR_CODE;
const std::string EVENT = "event";
const std::string TRUE_STR = "t" ;
const std::string FALSE_STR = "f" ;
const char NOT = '~';
const std::string NONE_STR = "None";
const std::regex regexNegativeLiteral(R"(not\s(.+))");
inline std::filesystem::path ROOT;
const std::string ENCODING = "encoding";
const std::string INSTANCE = "instance";
const std::string LOGFILE = "logfile_weak.log";
const std::string TimestampToLogFileKey = "TimestampLogFile";
const std::string LogFileNameKey = "log-file-name";
const std::string PBConstraintImplementationKey = "pb-imp";
const std::string logKey = "log";
const std::string AlgorithmKey = "alg";
const std::string  LSU =  std::string("lsu");
const std::string  OBV =  std::string("obv");
const std::string  MB =  std::string("mb");
const std::string  polosat =  std::string("polosat");
const std::string  MB_INC =  std::string("mb-inc");
const std::string  OMB_C_INC = std::string("omb-c-inc");
const std::string  OMB_C = std::string("omb-c");
const std::string  WMB_INC = std::string("wmb-inc");
const std::string  WMB = std::string("wmb");
const std::string DefaultValueAlgorithm = MB;
const std::string numberOfClustersKey = "numberOfClusters";
const std::string pathDirMain = "";
const unsigned char SEED = 42;
const std::string shiftKey = "shift";
const std::string incrModeKey = "incr-mode";
const std::string searchModeKey = "search-mode";
const std::string pUnsatObvKey = "p-unsat-obv";
const std::string defaultPUnsatObvKey = "0.8";
const std::string pUnkownObvKey = "p-unknown-obv";
const std::string maxTimeIncompletePart = "max-time-incomplete-part";
const std::string polarityHeuristic = "polarity-heuristic";
const std::string aspInputsKey = "asp-input";
const std::string seedKey = "seed";
const std::string polOBV = "pol-obv";
const std::string polOBVClingo = "clingo";
const std::string defaultRandomPolOBV = polOBVClingo;
const std::string polarityHeuristicPol0 = "pol0";
const std::string polarityHeuristicTORC= "torc";
const std::string defaultPolarityHeuristic = polarityHeuristicPol0;
const std::string defaultMaxTimeIncompletePart = "inf";
const std::string defaultPUnkownObvKey = "0.9";
const std::string OBV_BSAggressiveAssumptionKey = "obv-aggressive-assumption";
const std::string itNumKey = "it-num";
const std::string conflictThr = "conflict-threshold";
const char BOTTOM = -1;
const char TOP = -BOTTOM;
const std::string  noshift =  std::string("noshift");
const std::string  shift =  std::string("shift");
const std::string  mixed =  std::string("mixed");

const size_t MinSizeCluster = 5;
// const size_t MinSizeCluster = INFPlus32;

const std::string DefaultItNum = "100";
const std::string DefaultSeed = "42";
const std::string DefaultConflictThreshold = "1000";

const std::string verboseKey = "verbose";
const std::string verboseDef = "1";
const std::string verboseLevel1 = "1";
const std::string verboseLevel2 = "2";

const std::string enableAlreadyDerivedFromAssumptionDetectionKey = "dfa";
const std::string enableAlreadyDerivedFromAssumptionDetectionDef = CONSTANTS::TRUE_STR;

const std::string TOLERANCE_PUNSATKey = "tolerance-p-unsat";
const std::string TOLERANCE_PUNSATDefault = "100";
const std::string TOLERANCE_PUNKNOWKey = "tolerance-p-unknown";
const std::string TOLERANCE_PUNKNOWDefault = "100";
}