#include "algorithms.h"
#include "./src/model/solver.h"
#include "./src/utils/stats.h"
#include "./src/model/propagatorPBImpNaive.h"

ClingoAssignment* LSU(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* &&softLiterals, UMNWeightFunction* weightFunction, ClingoAssignment* upperBoundAns) noexcept{

    int64_t upperBound = upperBoundAns == nullptr ? CONSTANTS::INFPlus64 : upperBoundAns->cost() - 1;
    PBConstraint* pb =  solver->createOptimizer(upperBound , std::move(softLiterals), weightFunction);
    #ifdef __debug__
        auto start = startTimer();
        double wallTimeLsu;
        LOG(LogLevel::INFO_1, "Starting LSU with upper bound: ",upperBound);
        LOG(LogLevel::INFO, "Weights: ",pb->weightFunction->toString(solver->program->mapLiteralId2Literal.get()), " - LSU");
    #endif

    solver->setNoConflictLimits();
    solver->clearAssumptions();
    solver->disableGetDerivedFromAssDetection();
    solver->disableRestDetection();

    const std::string verbose = ArgParse::getInstance()->get(CONSTANTS::verboseKey);
    setVSIDSHeuristic(solver->program->ctl);

    ClingoAssignment* optAnswerSet = upperBoundAns;
    int64_t optCost = CONSTANTS::INFMinus64;
    std::string stringOutput;

    bool usingCluster = pb->weightFunction != solver->program->weightFunction.get();

    const size_t maxIterations = CONSTANTS::INFPlus64;
    size_t countIterations = 0;
    while(countIterations < maxIterations){
        #ifdef __debug__
            solver->restartWallTimePropagators();
        #endif
        std::pair<ClingoAssignment *, const ClingoResult> pairAssignmentResult = solver->solve(assumptions);
        const ClingoResult& result = pairAssignmentResult.second;
        ClingoAssignment* answerSet = pairAssignmentResult.first;

        const bool &isOptimizationProblem = solver->program->isOptimizationProblem;
        const bool &isSat = result.isSat();
        const bool &halt = !isSat || !isOptimizationProblem;
        if(halt){
            if(isSat) optAnswerSet = answerSet;
            break;
        }


        int64_t costCluster = answerSet->cost(pb->weightFunction);
        assert(costCluster <= pb->upperBound);

        int64_t costProgram = usingCluster ? answerSet->cost() : costCluster;

        if(optCost == CONSTANTS::INFMinus64 || costProgram < optCost){
            AnswersetsPool::getInstance()->deleteAnswerset(optAnswerSet);
            optAnswerSet = answerSet;
            optCost = costProgram;
            // Outputting answer set
            optAnswerSet->foundNewAnswerset("", verbose);
        }else  AnswersetsPool::getInstance()->deleteAnswerset(answerSet);


        #ifdef __debug__
            wallTimeLsu = elapsedTime(start);
            LOG(LogLevel::INFO, "Current model: ", answerSet->toAnswerSetString(solver->program->softLiterals.get()), " - LSU");
            LOG(LogLevel::INFO, "Current opt model: ", optAnswerSet->toAnswerSetString(solver->program->softLiterals.get()) , " - LSU");
            if(usingCluster) LOG(LogLevel::INFO, "Current cost cluster: ", costCluster, " - LSU");
            LOG(LogLevel::INFO, "Current cost program: ", costProgram, " - LSU");
            const Statistics* stats = Statistics::getInstance();
            LOG(LogLevel::INFO_1,"Wall time: ",wallTimeLsu,"s Statistics Solver: ", stats, " - LSU");
        #endif

        pb->updateUpperBound(costCluster - 1);
        ++countIterations;
    }

    return optAnswerSet;
}