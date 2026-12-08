#include "algorithms.h"
#include "./src/model/solver.h"
#include <random>
#include "./src/utils/stats.h"
#include <cmath>


ClingoAssignment* MBInc(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals, double timeLimit, size_t k) noexcept{
   

    size_t itNum = k == CONSTANTS::INFPlus64 ? std::stoi(ArgParse::getInstance()->get(CONSTANTS::itNumKey)) : k;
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
    const size_t &sizeTargets = targets->size();

    bool allPermutations = sizeTargets <= 8;
    bool allPermutationsDone = false;
    
    #ifdef __debug__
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
        #ifdef __debug__
            if(answerset != nullptr) LOG(LogLevel::INFO_2,"Difference from previous answer set. ASY: ",answerset->asymmetricInclusionDistance(*ansPrime), " OL: ", answerset->overlapDistance(*ansPrime));
        #endif
        if(answerset == nullptr || costPrime < cost){
            if(answerset != nullptr){ 
                #ifdef __debug__
                    LOG(LogLevel::INFO_2,"Difference from previous answer set. ASY: ",answerset->asymmetricInclusionDistance(*ansPrime), " OL: ", answerset->overlapDistance(*ansPrime));
                #endif
                AnswersetsPool::getInstance()->deleteAnswerset(answerset);
            }
            answerset = ansPrime;
            cost = costPrime;
        }else{ 
            AnswersetsPool::getInstance()->deleteAnswerset(ansPrime);
        }

        if(r == 1 || plain || sizeTargets == 1){
            if(!allPermutations){
                #ifdef __debug__
                    LOG(LogLevel::INFO,"Shuffling at iteration ",i," - MBInc");
                    auto startTimeShuffling = startTimer();
                #endif
                std::shuffle(targets->begin(), targets->end(), gen);
                #ifdef __debug__
                    auto endTimeShuffling = elapsedTime(startTimeShuffling);
                    LOG(LogLevel::INFO,"Shuffling time: ",endTimeShuffling);
                #endif
            }else{
                #ifdef __debug__
                    LOG(LogLevel::INFO,"Next Permutation at iteration ",i," - MBInc");
                    auto startTimePermutation = startTimer();
                #endif
                    allPermutationsDone = !std::next_permutation(targets->begin(), targets->end());
                #ifdef __debug__
                    auto endTimePermutation = elapsedTime(startTimePermutation);
                    LOG(LogLevel::INFO,"Permutation Generation Time: ",endTimePermutation);
                #endif
            }
        }

        auto elaspedWallTime = activatedTimeLimit ? getWallTime() : CONSTANTS::INFPlus32;
        const bool halt = allPermutationsDone || (activatedTimeLimit && elaspedWallTime >= timeLimit);
        if(halt){
            #ifdef __debug__
                LOG(LogLevel::INFO_1,"(MB) Halting! elaspedWallTime: ",elaspedWallTime, " timeLimit: ",timeLimit, " sizeTargets: ",sizeTargets, " allPermutationsDone: ",allPermutationsDone);
            #endif
            goto endIteration;
        }
        
        #ifdef __debug__
            const double endIterationTime = elapsedTime(startIterationTime);
            const Statistics* stats = Statistics::getInstance();
            LOG(LogLevel::INFO_1,"(MB) Iteration ",i," Duration: ",endIterationTime, " Upper Bound: ",AnswersetsPool::getInstance()->upperBound," Cost: ",cost," Statistics: ",stats,", - MBInc");
        #endif
    }

endIteration:
    #ifdef __debug__
        const double endIterationTime = elapsedTime(startIterationTime);
        const Statistics* stats = Statistics::getInstance();
        LOG(LogLevel::INFO_2,"(MB) End Mr Beaver Duration: ",endIterationTime, " Upper Bound: ",AnswersetsPool::getInstance()->upperBound," Cost: ",cost," Statistics: ",stats,", - MBInc");
    #endif
    return answerset;
}


ClingoAssignment* MB(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals) noexcept{
    std::string maxTimeStr = ArgParse::getInstance()->get(CONSTANTS::maxTimeIncompletePart);
    const double maxTimeLimitMrBeaverInc = maxTimeStr == CONSTANTS::INFSTR ? CONSTANTS::INFPlus32 : std::stod(maxTimeStr)  ;
    #ifdef __debug__
        LOG(LogLevel::INFO_1,"(MB) Starting Mr Beaver with literals: ",targetLiterals);
    #endif
    ClingoAssignment* answerSet = MBInc(solver, assumptions, targetLiterals, maxTimeLimitMrBeaverInc);
    return LSU(solver, assumptions, nullptr, nullptr, answerSet);
}
