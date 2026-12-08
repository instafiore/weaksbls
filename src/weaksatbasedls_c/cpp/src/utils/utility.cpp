#include "utility.h"
#include "constants.h"
#include <assert.h>
#include "logger.h"
#include "stats.h"
#include "./src/algorithms/algorithms.h"

std::ostream& operator<<(std::ostream& out, const Cluster& cluster){ return out<<cluster.toString();}

int64_t meanCluster(const Cluster& cluster, UMNWeightFunction* weight){
    int64_t sum = 0;
    const size_t &n = cluster.literals.size();
    for(const Literal* l: cluster.literals) sum += weight->at(l->id);
    return n > 0 ? sum / n : 0;
}


void ArgParse::addArgument(const Argument& a){
    std::string defaultValueDescString = a.defaultValue != std::string() ? std::string(" (default: "+a.defaultValue+")") : std::string();
    std::string desc = a.desc + defaultValueDescString;
    std::string longDesc = a.longDesc != std::string() ? a.longDesc : a.desc + defaultValueDescString;
    cmd.addArgWithNameOnly(a.name, a.isWithValue, a.isRequired, desc, longDesc, a.defaultValue, a.valueSpecifier);
    arguments.push_back(a);
}

// Classes

ArgParse::ArgParse(int argc, char ** argv): cmd(argc, argv, Args::CmdLine::HandlePositionalArguments){
    cmd.addHelp(true, argv[ 0 ], "A Sat Based Local Search Algorithm for Weak Constraints").setPositionalDescription(CONSTANTS::aspInputsKey);
    this->addArgument(Argument::Builder(CONSTANTS::TimestampToLogFileKey).withDesc("To set timestamp to log").withLongDesc("Whether to set or not the time stamp to log file").withDefaultValue(CONSTANTS::TRUE_STR).withValidValues({CONSTANTS::TRUE_STR, CONSTANTS::FALSE_STR}).build());
    this->addArgument(Argument::Builder(CONSTANTS::LogFileNameKey).isWithValue().withDesc("Path for log file").withLongDesc("The path to the file where to log").withDefaultValue(CONSTANTS::LOGFILE).build());
    this->addArgument(Argument::Builder(CONSTANTS::logKey).isWithValue().withDesc("Defining a log level").withLongDesc("The log level to be used").withDefaultValue(Logger::levelToString(LogLevel::INFO)).withValidValues(getLogLevelNames()).build());
    this->addArgument(Argument::Builder(CONSTANTS::AlgorithmKey).isWithValue().withDesc("Defining the algorithm to use").withLongDesc("Defining the algorithm to use to minimize").withDefaultValue(CONSTANTS::DefaultValueAlgorithm).withValidValues(getAlgorithmNames()).build());
    this->addArgument(Argument::Builder(CONSTANTS::OBV_BSAggressiveAssumptionKey).isWithValue().withDesc("Whether to use 'aggressive' assumptions with alg OBV").withLongDesc("Whether to use 'aggressive' assumptions with alg OBV. If this is argument is true when a sat call returns sat the literal is assumed false").withDefaultValue(CONSTANTS::TRUE_STR).withValidValues({CONSTANTS::TRUE_STR, CONSTANTS::FALSE_STR}).build());
    this->addArgument(Argument::Builder(CONSTANTS::polOBV).isWithValue().withDesc("Probability for polarity false in the OBV algorithm. If p=clingo using clingo default polarity").withDefaultValue(CONSTANTS::defaultRandomPolOBV).withRegex(Decimal01OrClingo()).build());
    this->addArgument(Argument::Builder(CONSTANTS::itNumKey).isWithValue().withDesc("Number of iterations of OBV in mb-inc").withDefaultValue(CONSTANTS::DefaultItNum).withRegex(UnsignedInteger()).build());
    this->addArgument(Argument::Builder(CONSTANTS::TOLERANCE_PUNSATKey).isWithValue().withDesc("Tolerance for consecutive unsat calls").withDefaultValue(CONSTANTS::TOLERANCE_PUNSATDefault).withRegex(UnsignedInteger()).build());
    this->addArgument(Argument::Builder(CONSTANTS::TOLERANCE_PUNKNOWKey).isWithValue().withDesc("Tolerance for consecutive unknown calls").withDefaultValue(CONSTANTS::TOLERANCE_PUNKNOWDefault).withRegex(UnsignedInteger()).build());
    this->addArgument(Argument::Builder(CONSTANTS::conflictThr).isWithValue().withDesc("Conflict threshold").withLongDesc("After this number of conflict the solve call is assumed UNSAT").withDefaultValue(CONSTANTS::DefaultConflictThreshold).withRegex(UnsignedIntegerOrUmax()).build());
    this->addArgument(Argument::Builder(CONSTANTS::shiftKey).isWithValue().withDesc("Shift mode").withDefaultValue(CONSTANTS::mixed).withValidValues({CONSTANTS::noshift, CONSTANTS::shift, CONSTANTS::mixed}).build());
    this->addArgument(Argument::Builder(CONSTANTS::pUnsatObvKey).isWithValue().withDesc("Heuristic consecutive unsat").withLongDesc("Heuristic consecutive unsat. After p consecutive unsat the obv iteration is halted").withDefaultValue(CONSTANTS::defaultPUnsatObvKey).withRegex(Decimal01()).build());
    this->addArgument(Argument::Builder(CONSTANTS::pUnkownObvKey).isWithValue().withDesc("Heuristic consecutive unkown").withLongDesc("Heuristic consecutive unkown. After p consecutive unkown the obv iteration is halted").withDefaultValue(CONSTANTS::defaultPUnkownObvKey).withRegex(Decimal01()).build());
    this->addArgument(Argument::Builder(CONSTANTS::maxTimeIncompletePart).isWithValue().withDesc("Max time for incomplete part").withLongDesc("Max time for incomplete part. After this threshold time the incomplete part is halted").withDefaultValue(CONSTANTS::defaultMaxTimeIncompletePart).withRegex(UnsignedIntegerOrInf()).build());
    this->addArgument(Argument::Builder(CONSTANTS::polarityHeuristic).isWithValue().withDesc("Polarity heuristic for incomplete part").withDefaultValue(CONSTANTS::defaultPolarityHeuristic).withValidValues({CONSTANTS::polarityHeuristicPol0, CONSTANTS::polarityHeuristicTORC}).build());
    this->addArgument(Argument::Builder(CONSTANTS::aspInputsKey).isWithValue().withDesc("Asp encodings").build());
    this->addArgument(Argument::Builder(CONSTANTS::seedKey).isWithValue().withDesc("Seed").withDefaultValue(CONSTANTS::DefaultSeed).withRegex(UnsignedInteger()).build());
    this->addArgument(Argument::Builder(CONSTANTS::verboseKey).isWithValue().withDesc("1: cost and time per answer set\n2: cost, time, and answer set").withDefaultValue(CONSTANTS::verboseDef).withValidValues({CONSTANTS::verboseLevel1, CONSTANTS::verboseLevel2}).build());
    this->addArgument(Argument::Builder(CONSTANTS::enableAlreadyDerivedFromAssumptionDetectionKey).isWithValue().withDesc("Whether to enable detection of soft literals derived by assumptions in the OVA algorithm.").withDefaultValue(CONSTANTS::enableAlreadyDerivedFromAssumptionDetectionDef).withValidValues({CONSTANTS::TRUE_STR, CONSTANTS::FALSE_STR}).build());
    // parsing arguments
    cmd.parse();

    this->checkArguments();
}

void ArgParse::checkArguments(){
       
        for(const Argument& a: arguments){
            std::string key = a.name;
            const std::unordered_set<std::string> possibleValue = a.validValues;
            bool defined = this->isDefined(key) && possibleValue.size() > 0;
            if(defined){
                std::string value = this->get(key);
                if(possibleValue.find(value) == possibleValue.end()){
                    std::ostringstream out;
                    out<<"Value: "<<value<<" for argument: "<<key<<"  not accepted. Possible values are: "<<possibleValue;
                    throw Args::BaseException(out.str());
                }
            }

            const PrintableRegex &regex = a.regex;
            defined = this->isDefined(key) && regex != PrintableRegex();
            if(defined){
                std::string value = this->get(key);
                if(!std::regex_match(value,regex)){
                    std::ostringstream out;
                    out<<"Value: "<<value<<" for key: "<<key<<"  not accepted, regex: "<<regex;
                    throw Args::BaseException(out.str());
                }
            }
            
        }
}   


void cleanup() noexcept{
    Statistics* stats = Statistics::getInstance();
    ArgParse::cleanup();
    #ifdef __debug__
        LOG(LogLevel::ALWAYS,stats);
        LOG(LogLevel::ALWAYS, "Exiting with exit code: ",CONSTANTS::EXIT_CODE);
        Logger::cleanup();
    #endif
    std::cout<<stats<<std::endl;
}