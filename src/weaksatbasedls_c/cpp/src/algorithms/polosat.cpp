#include "algorithms.h"

std::pair<ClingoAssignment*, const ClingoResult> polosat(ClingoSolver* solver, const std::vector<int32_t>& assumptions) noexcept{


    std::string obvConfThr = ArgParse::getInstance()->get(CONSTANTS::conflictThr);
    solver->setConflictLimit(obvConfThr);

    solver->setPolarity0(1);

    std::pair<ClingoAssignment *, ClingoResult> pairRes = solver->solve(assumptions);
    const ClingoResult& resultTrivial = pairRes.second; 
    ClingoAssignment* optimalAnswerSet  = pairRes.first;
    
    if(!resultTrivial.isSat()) return pairRes;

    optimalAnswerSet->foundNewAnswerset("polosat - ");
    bool isGoodEpoch = true;

    while(isGoodEpoch){
        std::vector<const Literal*>* B = &optimalAnswerSet->trueSoftLiterals;
        isGoodEpoch = false;
        while(B->size() > 0){
            const Literal* l = B->back(); B->pop_back();
            
            bool isAlreadyTrueDerivedFromCurrentAssumptions = solver->derivedFromCurrentAssumptions(l->id); // cache
            if(isAlreadyTrueDerivedFromCurrentAssumptions) continue;

            solver->setRest(optimalAnswerSet);
            std::vector<clingo_literal_t> assPolosat{not_(l->id)};
            extendVector(assPolosat, assumptions);
            std::pair<ClingoAssignment *, const ClingoResult> pairResPrime = solver->solve(assPolosat);
            const ClingoResult& res = pairResPrime.second; 
            ClingoAssignment* sigma  = pairResPrime.first;
            if(res.isSat() && sigma->cost() < optimalAnswerSet->cost()){
                AnswersetsPool::getInstance()->deleteAnswerset(optimalAnswerSet);
                optimalAnswerSet = sigma;
                pairRes.second = res;
                isGoodEpoch = true;
                B = &optimalAnswerSet->trueSoftLiterals;
                optimalAnswerSet->foundNewAnswerset("polosat - ");
            }else AnswersetsPool::getInstance()->deleteAnswerset(sigma);
        }
    }

    return pairRes;
}

