#include "algorithms.h"
#include "./src/utils/stats.h"

inline void ums(const int& i, const ClingoAssignment& answeSet, Vector<const Literal*>& targets) noexcept{
    int k = i - 1;
    for(int j = i-1; j >= 0; --j){
        const Literal* target = targets.get(j);
        if(answeSet.isFalse(target->id)){
            if(j != k){
                const Literal* x = targets.get(j);
                const Literal* y = targets.get(k);
                targets.set(j, y);
                targets.set(k, x);
            }
            --k;
        }
    }
}

ClingoAssignment* OBV(ClingoSolver* solver, const std::vector<int32_t>& assumptions, Vector<const Literal*>* targetLiterals, bool toUseUms) noexcept{

    auto argparse = ArgParse::getInstance();
    const bool OBV_BSAggressiveAssumption = ArgParse::getInstance()->get(CONSTANTS::OBV_BSAggressiveAssumptionKey) == CONSTANTS::TRUE_STR;
    const std::string pol0Arg = ArgParse::getInstance()->get(CONSTANTS::polOBV);
    const size_t tolerancePUnsat = stoi(ArgParse::getInstance()->get(CONSTANTS::TOLERANCE_PUNSATKey));
    const size_t tolerancePUnknown = stoi(ArgParse::getInstance()->get(CONSTANTS::TOLERANCE_PUNKNOWKey));
    const bool polClingo = pol0Arg == CONSTANTS::polOBVClingo;
    const std::string verbose = ArgParse::getInstance()->get(CONSTANTS::verboseKey);
    double pRandomPol0 = 0;
    if(!polClingo) pRandomPol0 = std::stod(ArgParse::getInstance()->get(CONSTANTS::polOBV));
    bool pRandomPol0Equal1 = pRandomPol0 == 1;
    int64_t sumFixedTrue = 0;
    size_t numberOfConsecutiveUnsat = 0;
    size_t numberOfConsecutiveUnknown = 0;
    size_t numberOfSolve = 0;
    const double thPUnsatObv = std::stod(argparse->get(CONSTANTS::pUnsatObvKey));
    const double thPUnknownObv = std::stod(argparse->get(CONSTANTS::pUnkownObvKey));
    double pUnsatObv = 0;
    double pUnkownObv = 0;
    double pUnsatObvPrev = 0;
    double pUnkownObvPrev = 0;
    const bool torc = argparse->get(CONSTANTS::polarityHeuristic) == CONSTANTS::polarityHeuristicTORC;
    std::string obvConfThr = ArgParse::getInstance()->get(CONSTANTS::conflictThr);
    const UMNWeightFunction* weight = solver->program->weightFunction.get();
    Vector<const Literal*>* targets = targetLiterals == nullptr ? solver->program->softLiterals.get() : targetLiterals;
    const std::string umsString = toUseUms ?  "UMS-" : "";
    const int& n = targets->size();

    #ifdef __debug__
        LOG(LogLevel::DEBUG, "Running trivial call");
    #endif
    solver->setNoConflictLimits();
    if(!polClingo){
        if(pRandomPol0Equal1){
            solver->setPolarity0(1);
        }
        else{
            const std::unique_ptr<const Assignment> randomAss(Assignment::randomAssignmentForSoft(solver->program.get(), pRandomPol0));
            solver->setPolarityBasedOnAssignment(randomAss.get());
        }
    }
    solver->clearAssumptions();
    std::pair<ClingoAssignment *, const ClingoResult> pairAssignmentResultTrivial = solver->solve(assumptions);
    solver->setConflictLimit(obvConfThr);
    // // Reset Target Optmistic
    // solver->setPolarity0(1);
    const ClingoResult& resultTrivial = pairAssignmentResultTrivial.second; 
    ClingoAssignment* answerset  = pairAssignmentResultTrivial.first;
    #ifdef __debug__
        LOG(LogLevel::DEBUG, "Trivial Answer Set Cost: ", answerset->cost());
    #endif
    if(!resultTrivial.isSat()) assert(false);

    int64_t cost = answerset->cost();
    const Assignment* currOpt = AnswersetsPool::getInstance()->getOptimalAnswerSet();
    int64_t costOpt = currOpt != nullptr ? currOpt->costProgram : answerset->cost();
    answerset->foundNewAnswerset(umsString+"OBV - ", verbose);
    // std::vector<clingo_literal_t> assumptionOBVIds;
    Statistics* stats = Statistics::getInstance();
    if(torc) solver->setRest(answerset); // TORC

    for(int i = n-1; i >= 0; --i){
        const Literal* const &target = targets->get(i);
        if(answerset->isFalse(target->id)){
            #ifdef __debug__ 
                LOG(LogLevel::DEBUG, "Perfect ! ",target," is already false !");
            #endif
            // assumptionOBVIds.push_back(not_(target->id));
            solver->addAssumption(not_(target->id));
        }else{
            #ifdef __debug__
                LOG(LogLevel::DEBUG, "No ! ",target," is true, trying to set it to false");
            #endif
            std::vector<clingo_literal_t> assumptionIdsTry(assumptions);
            assumptionIdsTry.push_back(not_(target->id));
            #ifdef __debug__
                LOG(LogLevel::DEBUG, "Assuming ",target, " to false");
            #endif
            ++numberOfSolve;
            // Solving
            bool isSat = false;
            bool isUnSat = true;
            bool isUnknown = false;
            bool isAlreadyTrueDerivedFromCurrentAssumptions = solver->derivedFromCurrentAssumptions(target->id); // cache
            
            if(!isAlreadyTrueDerivedFromCurrentAssumptions){
                std::pair<ClingoAssignment *, const ClingoResult> pairAssignmentResult = solver->solve(assumptionIdsTry);
                // std::pair<ClingoAssignment *, const ClingoResult> pairAssignmentResult = polosat(solver, assumptionIdsTry);
                const ClingoResult& result = pairAssignmentResult.second; 
                ClingoAssignment* answerSetPrime = pairAssignmentResult.first;
                isSat = result.isSat();
                isUnSat = result.isUnsat();
                isUnknown = result.isUnkown();

                if(isSat){
                    #ifdef __debug__
                        LOG(LogLevel::DEBUG, target," Can be false !");
                    #endif
                    numberOfConsecutiveUnsat = 0;
                    numberOfConsecutiveUnknown = 0;
                    if(OBV_BSAggressiveAssumption) solver->addAssumption(not_(target->id));
                    const int64_t& costAnsPrime = answerSetPrime->cost();
                    // if(costAnsPrime < cost || true){
                    if(costAnsPrime < cost){
                        #ifdef __debug__
                            if(answerset != nullptr) LOG(LogLevel::DEBUG,"[OBV] Difference from previous answer set. ASY: ",answerset->asymmetricInclusionDistance(*answerSetPrime), " OL: ", answerset->overlapDistance(*answerSetPrime));
                        #endif
                        AnswersetsPool::getInstance()->deleteAnswerset(answerset);
                        answerset = answerSetPrime;
                        cost =  costAnsPrime;
                        answerset->foundNewAnswerset(umsString+"OBV - ", verbose);
                        const Assignment* currOpt = AnswersetsPool::getInstance()->getOptimalAnswerSet();
                        costOpt = currOpt != nullptr ? currOpt->costProgram : answerset->cost();
                        if(torc) solver->setRest(answerset); // TORC
                        pUnsatObvPrev = pUnsatObv; 
                        pUnkownObvPrev = pUnkownObv; 
                        if(toUseUms) ums(i, *answerset, *targets);
                    }else AnswersetsPool::getInstance()->deleteAnswerset(answerSetPrime);
                }
            }

            if(isAlreadyTrueDerivedFromCurrentAssumptions){
                stats->increaseGenericStat("skippedBecauseAlreadyImpliedByAssumptions", 1);
                #ifndef NDEBUG
                    LOG(LogLevel::INFO, "[Already implied] Skipping solve call for ", solver->program->mapLiteralId2Literal->get(target->id), " because is already implied by assumptions");
                #endif   
            }

            if(isUnSat){
                #ifdef __debug__
                    LOG(LogLevel::DEBUG, target," Cannot be false !");
                #endif
                if(!isAlreadyTrueDerivedFromCurrentAssumptions) ++numberOfConsecutiveUnsat;
                solver->addAssumption(target->id);
                sumFixedTrue += weight->at(target->id);
            }else if(isUnknown){
                // solver->addAssumption(target->id);
                // sumFixedTrue += weight->at(target->id);

                #ifdef __debug__
                    LOG(LogLevel::DEBUG, target," Cannot be false ! (conflicts)");
                #endif
                ++numberOfConsecutiveUnknown;
            }else{assert(isSat);}


            const size_t& numerOfChoices = stats->statsLastSolve["choices"];
            if(numberOfSolve > 0){
                pUnsatObv = numberOfSolve > tolerancePUnsat ? numberOfConsecutiveUnsat / static_cast<double>(numberOfSolve): 0; 
                pUnkownObv = numberOfSolve > tolerancePUnknown ? numberOfConsecutiveUnknown / static_cast<double>(numberOfSolve): 0;
            }
            const bool halt = (isSat && numerOfChoices == 0) || sumFixedTrue >= costOpt || pUnkownObv > thPUnknownObv || pUnsatObv > thPUnsatObv;
            if(halt){
                #ifdef __debug__
                    LOG(LogLevel::INFO_2,umsString+"OBV halted ! iteration i: ",n-1-i," numberOfSolve: ",numberOfSolve," pUnkownObv: ",pUnkownObv," pUnsatObv: ",pUnsatObv," numberOfFixedTrue: ",sumFixedTrue," is Sat: ",isSat," numerOfChoices: ",numerOfChoices,"  costOpt: ",costOpt, " numberOfConsecutiveUnsat: ",numberOfConsecutiveUnsat);
                #endif  
                goto end_iteration;
            }
            #ifdef __debug__
                LOG(LogLevel::INFO_2,umsString+"OBV Finished iteration i: ",n-1-i," numberOfSolve: ",numberOfSolve," pUnkownObv: ",pUnkownObv," pUnsatObv: ",pUnsatObv," thPUnsatObv: ",thPUnsatObv," thPUnknownObv: ",thPUnknownObv," assumptions size: ",solver->assumptions.size()," numberOfFixedTrue: ",sumFixedTrue," costOpt: ",costOpt, " numberOfConsecutiveUnsat: ",numberOfConsecutiveUnsat);
            #endif
        }
    }

end_iteration:
    stats->increaseGenericStat("pUnsatObv", pUnsatObv);
    stats->increaseGenericStat("pUnkownObv", pUnkownObv);
    stats->increaseGenericStat("pUnsatObvPrev", pUnsatObvPrev);
    stats->increaseGenericStat("pUnkownObvPrev", pUnkownObvPrev);
    stats->increaseGenericStat("iteraionsOBV", 1);
    return answerset;
}

