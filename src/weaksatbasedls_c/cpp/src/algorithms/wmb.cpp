#include "algorithms.h"
#include "./src/model/solver.h"
#include <random>
#include "./src/utils/stats.h"



ClingoAssignment* WMBInc(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals, double timeLimit) noexcept{
    
    size_t itNum = std::stoi(ArgParse::getInstance()->get(CONSTANTS::itNumKey));
    std::string alg = ArgParse::getInstance()->get(CONSTANTS::shiftKey);
    const bool &activatedTimeLimit = timeLimit != CONSTANTS::INFPlus32;

    ClingoAssignment* answerset = nullptr;
    int64_t cost = CONSTANTS::INFPlus64;
    std::mt19937 gen(std::stoi(ArgParse::getInstance()->get(CONSTANTS::seedKey)));

    const bool mixed = alg == CONSTANTS::mixed;
    const bool shift = alg == CONSTANTS::shift;
    const bool noshift = alg == CONSTANTS::noshift;
    const bool plain = shift || noshift; 

    Vector<const Literal*>* targets = targetLiterals == nullptr ? solver->program->softLiterals.get() : targetLiterals;
    Program* const &program = solver->program.get();
    auto pairLiteralsIndexes = program->flatPartition(CONSTANTS::MinSizeCluster);
    targets = &pairLiteralsIndexes.first;
    std::vector<size_t>& indexes = pairLiteralsIndexes.second;
    const size_t clusters = indexes.size() - 1;
    #ifdef __debug__
        const size_t &sizeTargets = targets->size();
        Clock::time_point startIterationTime;
    #endif
    
    for(size_t i = 0; i < itNum; ++i){
        #ifdef __debug__
            startIterationTime = startTimer();
            LOG(LogLevel::INFO, "Starting Iteration ",i," Mrs Beaver - MBInc");
        #endif

        size_t r = i % 2;
        ClingoAssignment* ansPrime = OBV(solver, assumptions, targets, (mixed && r == 0) || shift);
        const int64_t& costPrime = ansPrime->cost();
        if(answerset == nullptr || costPrime < cost){
            if(answerset != nullptr) AnswersetsPool::getInstance()->deleteAnswerset(answerset);
            answerset = ansPrime;
            cost = costPrime;
        }else{ 
            AnswersetsPool::getInstance()->deleteAnswerset(ansPrime);
        }

        
        if(r == 1 || plain){
            #ifdef __debug__
                LOG(LogLevel::INFO,"Shuffling at iteration ",i," - MBInc");
                auto startTimeShuffling = startTimer();
            #endif
            
            auto b = targets->begin();
            for(size_t j = 0; j < clusters; ++j){
                size_t s = indexes[j];
                size_t e = indexes[j+1];
                if(e-s == 1) continue;
                #ifdef __debug__
                    const Literal* lStart = targets->get(s);
                    const Literal* lEnd = e < targets->size() ? targets->get(e) : nullptr;
                    LOG(LogLevel::INFO, "Shuffling between ",lStart," j: ",s,"  and ",lEnd," j: ",e);
                #endif
                std::shuffle(b+s, b+e, gen);
            }
            #ifdef __debug__
                auto endTimeShuffling = elapsedTime(startTimeShuffling);
                LOG(LogLevel::DEBUG_3,"Shuffling time: ",endTimeShuffling);
            #endif
        }
        

        auto elaspedWallTime = activatedTimeLimit ? getWallTime() : CONSTANTS::INFPlus32;
        const bool halt = (activatedTimeLimit && elaspedWallTime >= timeLimit);
        if(halt){
            #ifdef __debug__
                LOG(LogLevel::INFO_2,"(Weighted MB) Halting! elaspedWallTime: ",elaspedWallTime, " timeLimit: ",timeLimit, " sizeTargets: ",sizeTargets);
            #endif
            goto endIteration;
        }
        
        #ifdef __debug__
            const double endIterationTime = elapsedTime(startIterationTime);
            const Statistics* stats = Statistics::getInstance();
            LOG(LogLevel::INFO_2,"(Weighted MB) Iteration ",i," Duration: ",endIterationTime, " Upper Bound: ",AnswersetsPool::getInstance()->upperBound," Cost: ",cost," Statistics: ",stats,", - MBInc");
        #endif
    }

endIteration:
    #ifdef __debug__
        const double endIterationTime = elapsedTime(startIterationTime);
        const Statistics* stats = Statistics::getInstance();
        LOG(LogLevel::INFO_1,"(Weighted MB) End Mr Beaver Iterations Duration: ",endIterationTime, " Upper Bound: ",AnswersetsPool::getInstance()->upperBound," Cost: ",cost," Statistics: ",stats,", - MBInc");
    #endif
    return answerset;
}

ClingoAssignment* WMB(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals) noexcept{
    std::string maxTimeStr = ArgParse::getInstance()->get(CONSTANTS::maxTimeIncompletePart);
    const double maxTimeLimitWeightedMrBeaverInc = maxTimeStr == CONSTANTS::INFSTR ? CONSTANTS::INFPlus32 : std::stod(maxTimeStr) ;
    ClingoAssignment* answerSet = WMBInc(solver, assumptions, targetLiterals, maxTimeLimitWeightedMrBeaverInc);
    return LSU(solver, assumptions, nullptr, nullptr, answerSet);
}
