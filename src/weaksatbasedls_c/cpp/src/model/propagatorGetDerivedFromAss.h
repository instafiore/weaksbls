#pragma once
#include "../utils/utility.h"
#include "propagator.h"
#include "solver.h"


bool initImpPropagatorGetDerivedFromAss(clingo_propagate_init_t *init, ClingoPropagator* prop);
bool propagateImpGetDerivedFromAss(clingo_propagate_control_t *control, clingo_literal_t const *changes, size_t size, ClingoPropagator* propagator);

struct PropagatorGetDerivedFromAss: public ClingoPropagator{

    PropagatorGetDerivedFromAss(std::string name, ClingoSolver* solver, Vector<const Literal*>* targets = nullptr);
    
    inline const Vector<const Literal*>& softLiterals() { return targets != nullptr ? *targets : *solver->program->softLiterals.get(); }
    inline const Vector<const Literal*>& programLiterals() override { return softLiterals(); }
    
    friend bool initImpPropagatorGetDerivedFromAss(clingo_propagate_init_t *init, ClingoPropagator* prop);
    friend bool propagateImpGetDerivedFromAss(clingo_propagate_control_t *control, clingo_literal_t const *changes, size_t size, ClingoPropagator* propagator);

    void addAssumption(const clingo_literal_t& l);
    void clearAssumptions();
    // inline bool derivedFromAssumptions(const clingo_literal_t& plit) noexcept{ return targetsDerivedFromAssumptions.find(plit) != targetsDerivedFromAssumptions.end(); }
    inline bool derivedFromAssumptions(const clingo_literal_t& plit) noexcept{ return targetsDerivedFromAssumptions->contains(plit); }

private:
    Vector<const Literal*>* targets;
    // unordered_set<clingo_literal_t> targetsDerivedFromAssumptions;
    std::unique_ptr<PerfectNSet<clingo_literal_t>> targetsDerivedFromAssumptions;
    Vector<clingo_literal_t> assumptions;
    // unordered_set<clingo_literal_t> assumptionsSlitIds;
    std::unique_ptr<PerfectNSet<clingo_literal_t>> assumptionsSlitIds;
};