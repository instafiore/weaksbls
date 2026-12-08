#include "propagatorPBImpNaive.h"
#include "solver.h"

std::pair<bool, bool> PropagatorPBConstraintImplementationNaive::updatePhase(clingo_literal_t const *literalIds, size_t size, size_t dl) noexcept{
    #ifdef __debug__
        LOG(LogLevel:: INFO, "changes: ", this->abs->solvingLiteralIdsToSolvingLiterals(literalIds, size), " level: ", dl, " - PropagatorPBConstraintImplementationNaive::updatePhase");
    #endif

    const int64_t &incW = computeCost(literalIds, size, nullptr, true);
    currentCost += incW;
    const int64_t &ub = abs->pbConstraint->upperBound;
    #ifdef __debug__
        int64_t actualCostC = actualCost();
        assert(actualCostC == currentCost);
        LOG(LogLevel::INFO, "Current cost: ", currentCost, " actualCostC: ",actualCostC, " upper bound: ", ub, " - PropagatorPBConstraintImplementationNaive::updatePhase");
    #endif

    return std::make_pair<bool,bool>(true, currentCost > ub);
}


int64_t PropagatorPBConstraintImplementationNaive::actualCost(){
    int64_t c = this->abs->weightSolvingLiterals->at(1);
    for(const clingo_literal_t &l: this->currentFalseSolvingLiteralIds){
        c += this->abs->weightSolvingLiterals->at(not_(l));
    }
    return c;
}

std::vector<clingo_literal_t>& PropagatorPBConstraintImplementationNaive::propagatePhase(clingo_propagate_control_t* control) noexcept{
    const int32_t &n = abs->solvingLiterals.size();
    for(int32_t i = n-1; i >= 0; --i){
        const SolvingLiteral*& solvingLiteral = abs->solvingLiterals[i];
        const clingo_literal_t &slitId = solvingLiteral->id;
        const bool undefined = (control != nullptr ? isUndef(clingo_propagate_control_assignment(control), slitId) : true);
        if(!undefined) continue;
        const int64_t pSum = possibleSum(slitId);
        const bool propagateLiteral = pSum > abs->pbConstraint->upperBound;
        if(propagateLiteral)
           S.push_back(not_(slitId));
        else break;
    }

    #ifdef __debug__
        LOG(LogLevel::INFO, "propagated literal: ",this->abs->solvingLiteralIdsToSolvingLiterals(S)," - PropagatorPBConstraintImplementationNaive::propagatePhase");
    #endif

    return S;
}


void PropagatorPBConstraintImplementationNaive::onLiteralsUndefined(clingo_propagate_control_t const *control, clingo_literal_t const *solvingLiteralIds, size_t size, size_t dl)noexcept{
    #ifdef __debug__
        LOG(LogLevel:: INFO, "undefined literals: ", this->abs->solvingLiteralIdsToSolvingLiterals(solvingLiteralIds, size), " level: ", dl, " - PropagatorPBConstraintImplementationNaive::onLiteralsUndefined");
    #endif

    #ifdef __debug__
        // const clingo_assignment_t* assigment = clingo_propagate_control_assignment(control);
        // std::vector<const SolvingLiteral*> trueLits = trueLitearls(assigment, this->abs->solvingLiterals);
        // std::vector<const SolvingLiteral*> falseLits = falseLitearls(assigment, this->abs->solvingLiterals);
        // std::vector<const SolvingLiteral*> undefLits = undefinedLitearls(assigment, this->abs->solvingLiterals);
        // LOG(LogLevel::DEBUG, "True literals: ",trueLits, "- PropagatorPBConstraintImplementationNaive::onLiteralsUndefined");
        // LOG(LogLevel::DEBUG, "False literals: ",falseLits, "- PropagatorPBConstraintImplementationNaive::onLiteralsUndefined");
        // LOG(LogLevel::DEBUG, "Undefined literals: ",undefLits, "- PropagatorPBConstraintImplementationNaive::onLiteralsUndefined");
    #endif

    int64_t decreaseCost = 0;

    // std::__1::vector<int> copy = currentFalseSolvingLiteralIds;
    for(size_t i = 0; i < size; ++i){
        // bool problem = currentFalseSolvingLiteralIds.size() == 0;
        // if(problem){
        //     log(LogLevel::DEBUG, "currentFalseSolvingLiteralIds: ",copy);
        // }
        currentFalseSolvingLiteralIds.pop_back();
        clingo_literal_t removedLiteralId = solvingLiteralIds[i];
        decreaseCost += abs->weightSolvingLiterals->at(removedLiteralId);
    }
    currentCost -= decreaseCost;
}