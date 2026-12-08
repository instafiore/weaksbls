#include "utils/logger.h"
#include "utils/constants.h"
#include "utils/utility.h"
#include "utils/args-parser/args-parser/all.hpp"
#include <iostream>
#include "runner.h"
#include "./src/model/assigment.h"
#include <csignal>
#include <sys/signal.h>

using namespace Args;


void signalHandler(int signum) {
    Assignment* optAnswer = AnswersetsPool::getInstance()->getOptimalAnswerSet();
    optAnswer->result.unkown();
    optAnswer->printAssignment();
    setExitCode(optAnswer->result.exitCode());
    cleanup();
    exit(CONSTANTS::EXIT_CODE);
}

int main(int argc, char ** argv) {

    try {

        signal(SIGINT, signalHandler);
        signal(SIGTERM, signalHandler);

        startWallTime();

        ArgParse::init(argc, argv);
        ArgParse* argparse = ArgParse::getInstance();
        StringList ASPInputsPositional = argparse->positional();
        if(argparse->isDefined("ASPInputs")){
            std::string ASPInputsParametersString = argparse->get("ASPInputs");
            StringList ASPInputsParameters = split(ASPInputsParametersString,'&');
            extendVector(ASPInputsPositional, ASPInputsParameters);
        }    

        if(ASPInputsPositional.size() == 0){
            throw BaseException("At least one ASP Input is required!");
        }

        #ifdef  __debug__
            std::string pathToLogFile = argparse->get(CONSTANTS::LogFileNameKey);
            bool lazyLogger = false;
            LogLevel logLevel = Logger::stringToLevel(argparse->get(CONSTANTS::logKey));
            Logger::init(pathToLogFile, lazyLogger, logLevel);
            LOG(LogLevel::INFO, std::string("ASP input files: "),ASPInputsPositional);
            std::cout<<"Debugging at: "<<pathToLogFile<<"\n";
        #endif
    
        std::ostringstream oss;
        oss<<std::string("ASP input files: ")<<ASPInputsPositional;
        std::cout<<oss.str()<<std::endl;
        
        Runner runner;
        ClingoResult result = runner.run();
        setExitCode(result.exitCode());
    } catch( Args::HelpHasBeenPrintedException & e) {
        return 0;
    } catch( const BaseException & x ) {
        outStream() << x.desc() << std::endl;
        setExitCode(CONSTANTS::ERROR_CODE, true);
    }catch (const std::exception & e) {
        // Standard library exceptions (std::runtime_error, std::bad_alloc, etc.)
        outStream() << "Unhandled std::exception: " << e.what() << std::endl;
        setExitCode(CONSTANTS::ERROR_CODE, true);

    } catch (...) {
        // Catch everything else (non-std exceptions, unknown)
        outStream() << "Unknown error occurred!" << std::endl;
        setExitCode(CONSTANTS::ERROR_CODE, true);
    }

    cleanup();
    return CONSTANTS::EXIT_CODE;
}
