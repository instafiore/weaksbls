#pragma once
#include "./src/utils/utility.h"
#include "propagatorPBAbstraction.h"
#include "propagator.h"
#include "assigment.h"


enum SolverDecisioner{
    Decision0
};

struct PropagatorGetRestLiterals;
struct PropagatorGetDerivedFromAss;

struct ClingoSolver {

    std::unique_ptr<Program> program;
    std::unique_ptr<ClingoPropagatorInitializer> initializer;
    std::vector<std::unique_ptr<ClingoPropagator>> propagators;
    ClingoPropagator* optimizer;
    // std::vector<std::unique_ptr<ClingoAssignment>> answerSets;
    ClingoAssignment* lastCallAnswerset;
    ClingoResult res;
    std::vector<clingo_literal_t> assumptions;
    // std::unique_ptr<UMNWeightFunction> unweighted;
    

    void registerPropagator(ClingoPropagator* prop, std::string name = "");

    ClingoSolver(std::vector<std::string> ASPInputs) noexcept;

    inline PBConstraint* createOptimizer(int64_t upperBound = CONSTANTS::INFPlus64, Vector<const Literal*>* &&softLiterals = nullptr, UMNWeightFunction* weightFunction = nullptr)noexcept{
        PBConstraint* pb = program->addPBConstraint(upperBound, std::move(softLiterals), weightFunction);
        PropagatorPBConstraint* pbProp = new PropagatorPBConstraint("PbProp", this, pb);
        registerPropagator(pbProp);
        optimizer = pbProp;
        return pb;
    }

    inline void setPolarity0(size_t priority = CONSTANTS::INFPlus32) noexcept { if(!changedPolTargets) return; changedPolTargets = false; this->program->setPolaritiesLocalSearch(nullptr, priority, nullptr); }
    inline void setPolarityBasedOnAssignment(const Assignment* ass, size_t priority = CONSTANTS::INFPlus32) noexcept { changedPolTargets = true; this->program->setPolaritiesLocalSearch(ass, priority, nullptr); }
    void setTORC(const Assignment* a, size_t priority = CONSTANTS::INFPlus32) noexcept;
    void setRest(const Assignment* a, size_t priority = CONSTANTS::INFPlus32) noexcept;
    std::pair<ClingoAssignment*, const ClingoResult> solve(const std::vector<clingo_literal_t>& assumptions = {}) noexcept;
    bool atLeast2Models(const std::vector<clingo_literal_t>* assumptions);

    void setConflictLimit(std::string max_conflicts);
    inline void setNoConflictLimits() noexcept { this->setConfiguration("solve/solve_limit","umax"); }

    void setConfiguration(std::string path, std::string value) {
        clingo_configuration_t *configuration;
        clingo_control_configuration(program->ctl, &configuration);
        setValueConfigurationClingo(configuration, path, value);
    }


    inline double getStatistic(std::string path) const noexcept { 
        const clingo_statistics_t *stats;
        handleError(clingo_control_statistics(this->program->ctl, &stats)); 
        return getValueStatisticClingo(stats, path); 
    }
    inline std::string lastCallAnswerSetToString() noexcept { return this->lastCallAnswerset ? this->lastCallAnswerset->toString() : std::string("No answer set given"); }
    bool derivedFromCurrentAssumptions(const clingo_literal_t& plit) noexcept;

    std::vector<const Literal*> literalIdsToLiterals(const std::vector<clingo_literal_t>& literalIds) noexcept{
        std::vector<const Literal*> res;
        MapLiteralId2Literal* mapLitId2Lit = this->program->mapLiteralId2Literal.get();
        for(size_t i = 0; i < literalIds.size(); ++i) res.push_back(mapLitId2Lit->get(literalIds[i]));
        return res;
    }
    const Literal* literalIdToLiteral(clingo_literal_t literalId) noexcept{
        return literalIdsToLiterals(std::vector<clingo_literal_t>{literalId})[0];
    }

    void enableRestDetection();
    void disableRestDetection();

    void enableGetDerivedFromAssDetection();
    void disableGetDerivedFromAssDetection();

    void addAssumption(const clingo_literal_t &l) noexcept;
    void clearAssumptions() noexcept;

    ~ClingoSolver();

    #ifdef __debug__
        inline void restartWallTimePropagators() noexcept { for(std::unique_ptr<ClingoPropagator>& p: propagators) p->resetTimes(); }
    #endif

    size_t countSolve = 0;

private:
    PropagatorGetRestLiterals* getterRestLiterals;
    PropagatorGetDerivedFromAss* getterDerivedFromAss;
    bool changedPolTargets;
    #ifdef __debug__
    double totalTimeSolve = 0;
    double totalTimeSolveReal = 0;
    double firstCallTime = 0;
    #endif


};