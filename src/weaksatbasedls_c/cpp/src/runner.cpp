#include "runner.h"

using namespace Args;
ClingoResult Runner::run(){

    auto start = startTimer();

    ArgParse* CMd = ArgParse::getInstance();
    CmdLine &cmd = ArgParse::getInstance()->cmd;
    StringList ASPInputs = cmd.positional();
    if(CMd->isDefined("ASPInputs")){
        std::string ASPInputsParametersString = CMd->get("ASPInputs");
        StringList ASPInputsParameters = split(ASPInputsParametersString,'&');
        extendVector(ASPInputs, ASPInputsParameters);
    }

    #ifdef __debug__
        LOG(LogLevel::INFO_1," Starting Weaksbsls");
    #endif
    

    std::string alg =  ArgParse::getInstance()->cmd.value("--"+CONSTANTS::AlgorithmKey);
    Assignment* answerSet = nullptr;
    ClingoSolver* solver = new ClingoSolver(ASPInputs);

    if(alg == CONSTANTS::LSU){
        answerSet = LSU(solver);
        answerSet->result.optimum();
    }else if(alg == CONSTANTS::OBV){
        answerSet = OBV(solver);
        answerSet->result.unkown();
    }else if(alg == CONSTANTS::MB_INC){
        answerSet = MBInc(solver);
        answerSet->result.unkown();
    }else if(alg == CONSTANTS::MB){
        answerSet = MB(solver);
        answerSet->result.optimum();
    }else if(alg == CONSTANTS::polosat){
        answerSet = polosat(solver).first;
        answerSet->result.unkown();
    }else if(alg == CONSTANTS::OMB_C_INC){
        answerSet = OMB_C_Inc(solver);
        answerSet->result.unkown();
    }else if(alg == CONSTANTS::OMB_C){
        answerSet = OMB_C(solver);
        answerSet->result.optimum();
    }else if(alg == CONSTANTS::WMB_INC){
        answerSet = WMBInc(solver);
        answerSet->result.unkown();
    }else if(alg == CONSTANTS::WMB){
        answerSet = WMB(solver);
        answerSet->result.optimum();
    }else{ assert(false); }


    std::ostringstream out;
    std::string answerOutString = answerSet->toOutputString();
    out<<answerOutString;
    const double elasped = elapsedTime(start);
    out<<"\nTime: "<<elasped<<"s"<<std::endl;

    std::string outString = out.str();
    std::cout<<outString<<std::endl;

    #ifdef __debug__
        LOG(LogLevel::ALWAYS,answerOutString);
    #endif

    return answerSet->result;
}