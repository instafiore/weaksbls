#include "algorithms.h"
#include "./src/model/solver.h"
#include <random>
#include "./src/utils/stats.h"

ClingoAssignment* OMB_C_Inc(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals, double timeLimit) noexcept{
    
    #ifdef __debug__
        LOG(LogLevel::INFO_1, "Starting OMB_C_Inc");
    #endif

    Program* const &program = solver->program.get();
    std::vector<Cluster> clusters = program->partition(CONSTANTS::MinSizeCluster);
    const bool &activatedTimeLimit = timeLimit != -1;

    const size_t& m = clusters.size();

    std::vector<clingo_literal_t> assumptionsMrBeaver(assumptions);
    ClingoAssignment* answerset = nullptr;
    int64_t cost = CONSTANTS::INFPlus64;
    Vector<const Literal *> processedLiterals;
    double it = std::stoi(ArgParse::getInstance()->get(CONSTANTS::itNumKey));
    double kd = it / m;
    size_t k = (int)kd;
    k = k <= 0 ? 1 : k;
    for(int i = m-1; i >= 0; --i){
        Cluster& cluster = clusters[i];
        #ifdef __debug__
            const Vector<const Literal *>& clusterLiterals = cluster.literals;
            LOG(LogLevel::INFO_1,"Cluster Size: ",clusterLiterals.size(), " Cluster(",i,"): ",cluster);
            LOG(LogLevel::INFO_1, "Calling MB with assumptions: ", solver->literalIdsToLiterals(assumptionsMrBeaver));
            auto startIterationTime = startTimer();
        #endif  

        ClingoAssignment* answerSetPrime =  MBInc(solver, assumptionsMrBeaver, &cluster.literals, timeLimit, k);
        if(answerSetPrime == nullptr) continue;
        int64_t costPrime = answerSetPrime->cost();
        if(cost == CONSTANTS::INFPlus64 || costPrime < cost){
            AnswersetsPool::getInstance()->deleteAnswerset(answerset);
            cost = costPrime;
            answerset = answerSetPrime;
        }else  AnswersetsPool::getInstance()->deleteAnswerset(answerSetPrime);
        

        for(const Literal* l: cluster.literals){
            assumptionsMrBeaver.push_back(answerset->isTrue(l->id) ? l->id : not_(l->id));
        }

        // for(const Literal* l: cluster.literals){
        //     processedLiterals.push_back(l);
        // }
        // solver->program->setPolaritiesLocalSearch(answerset, CONSTANTS::INFPlus32, &processedLiterals);

        #ifdef __debug__
            auto endIterationTime = elapsedTime(startIterationTime);
            const Statistics* stats = Statistics::getInstance();
            LOG(LogLevel::INFO_1,"(OMB-C-Inc) Duration: ",endIterationTime," Upper Bound: ",AnswersetsPool::getInstance()->upperBound, " Cluster: ",i," Cost: ", cost," AnswerSet: ",answerset," Statistics Clingo: ", stats);
        #endif

        auto elaspedWallTime = activatedTimeLimit ? getWallTime() : CONSTANTS::INFPlus32;
        const bool halt = (activatedTimeLimit && elaspedWallTime >= timeLimit);
        if(halt){
            #ifdef __debug__
                LOG(LogLevel::INFO_1, "(OMB-C-Inc) Halt!");
            #endif
            goto end;
        }
    }

end:
    return answerset;
}


ClingoAssignment* OMB_C(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals) noexcept{
    std::string maxTimeStr = ArgParse::getInstance()->get(CONSTANTS::maxTimeIncompletePart);
    const double maxTimeLimitBmoMrBeaverInc = maxTimeStr == CONSTANTS::INFSTR ? CONSTANTS::INFPlus32 : std::stod(maxTimeStr) ;
    ClingoAssignment* answerSet = OMB_C_Inc(solver, assumptions, targetLiterals, maxTimeLimitBmoMrBeaverInc);
    return LSU(solver, assumptions, nullptr, nullptr, answerSet);
}
