#include "propagatorGetDerivedFromAss.h"


PropagatorGetDerivedFromAss::PropagatorGetDerivedFromAss(std::string name, ClingoSolver* solver, Vector<const Literal*>* targets): ClingoPropagator(name, solver), targets(targets){
    this->init = &initImpPropagatorGetDerivedFromAss;
    this->propagate = &propagateImpGetDerivedFromAss;
}


bool initImpPropagatorGetDerivedFromAss(clingo_propagate_init_t *_init, ClingoPropagator* propagator){
    #ifdef __debug__
        auto start = startTimer();
    #endif
    if(propagator->clearIfNotEnabledInInit(_init)){return true;}
    PropagatorGetDerivedFromAss* propGetDerFromAss = static_cast<PropagatorGetDerivedFromAss*>(propagator);
    
    if(propGetDerFromAss->firstTime){
        propGetDerFromAss->initFirstTime(_init);
        size_t NSlits = propGetDerFromAss->solver->initializer->maxSolverLiteralId+1;
        size_t NPlits = propGetDerFromAss->solver->program->maxLiteralId+1;
        propGetDerFromAss->targetsDerivedFromAssumptions.reset(new PerfectNSet<clingo_literal_t>(NPlits));
        propGetDerFromAss->assumptionsSlitIds.reset(new PerfectNSet<clingo_literal_t>(NSlits));
    }
    
    // propGetDerFromAss->watchedLiterals.push_back(1);
    // #ifdef __debug__
        // LOG(LogLevel::INFO, "Adding watch to fact 1");
    // #endif
    // handleError(clingo_propagate_init_add_watch(_init, 1));
    for(const clingo_literal_t &l: propGetDerFromAss->assumptions){
        clingo_literal_t slit;
        clingo_propagate_init_solver_literal(_init, l, &slit);
        // propGetDerFromAss->assumptionsSlitIds.emplace(slit);
        propGetDerFromAss->assumptionsSlitIds->add(slit);
    }

    #ifdef __debug__
        LOG(LogLevel::INFO, propGetDerFromAss," adding watches");
    #endif
    for(const SolvingLiteral* slit: propGetDerFromAss->solvingLiterals){
        const clingo_literal_t &watchedLiteral = slit->id;
        bool alreadyInDerivedSet = false;
        for(const Literal* plit: slit->programLiterals){if(propGetDerFromAss->targetsDerivedFromAssumptions->contains(plit->id)) alreadyInDerivedSet = true; break;}
        if(alreadyInDerivedSet){
            #ifdef __debug__
                LOG(LogLevel::INFO_1, propGetDerFromAss->name," not adding watch @ ", watchedLiteral, " because already in set of derived lits from assumptions - initImpPropagatorGetDerivedFromAss");    
            #endif
            // handleError(clingo_propagate_init_remove_watch(_init, not_(watchedLiteral)));
            continue;
        }
        #ifdef __debug__
            LOG(LogLevel::DEBUG, propGetDerFromAss->name," adding watch @ ", watchedLiteral, " - initImpPropagatorGetDerivedFromAss");
        #endif
        propGetDerFromAss->watchedLiterals.push_back(watchedLiteral);
        handleError(clingo_propagate_init_add_watch(_init, watchedLiteral));
        #ifdef __debug__
            LOG(LogLevel::DEBUG, propGetDerFromAss->name," adding watch @ ", not_(watchedLiteral), " - initImpPropagatorGetDerivedFromAss");
        #endif
        handleError(clingo_propagate_init_add_watch(_init, not_(watchedLiteral)));
        propGetDerFromAss->watchedLiterals.push_back(not_(watchedLiteral));
    }



    #ifdef __debug__
        double elasped = elapsedTime(start);
        propagator->increaseStat("initTime",elasped);
    #endif

    propGetDerFromAss->firstTime = false;
    return true;
}


bool propagateImpGetDerivedFromAss(clingo_propagate_control_t *control, clingo_literal_t const *changes, size_t size, ClingoPropagator* propagator){
    #ifdef __debug__
        auto start = startTimer();
    #endif

    PropagatorGetDerivedFromAss* prop = static_cast<PropagatorGetDerivedFromAss*>(propagator);

    const clingo_assignment_t* assignment =  clingo_propagate_control_assignment(control);
    const size_t dl = clingo_assignment_decision_level(assignment);

    clingo_literal_t decisionLiteralId = CONSTANTS::TOP; 
    if(dl > 0) handleError(clingo_assignment_decision(assignment, dl, &decisionLiteralId));
    #ifdef __debug__
        const size_t rootLevel = clingo_assignment_root_level(assignment);
        LOG(LogLevel:: DEBUG,"root level: ", rootLevel," level: ", dl," decisionLit: ",prop->solver->initializer->mapSlitId2Slit->get(decisionLiteralId)," changes: ", prop->solvingLiteralIdsToSolvingLiterals(changes, size),", - propagateImpGetDerivedFromAss::updatePhase");
        LOG(LogLevel:: DEBUG,"root level: ", rootLevel," level: ", dl," decisionLit: ",prop->solver->initializer->mapSlitId2Slit->get(decisionLiteralId)," assumptions: ", prop->assumptions, " - propagateImpGetDerivedFromAss::updatePhase");
        LOG(LogLevel:: DEBUG,"root level: ", rootLevel," level: ", dl," decisionLit: ",prop->solver->initializer->mapSlitId2Slit->get(decisionLiteralId)," assumptionsSlit: ", prop->assumptionsSlitIds->toString(nullptr, false), " - propagateImpGetDerivedFromAss::updatePhase");
    #endif

    if(decisionLiteralId == 1 || prop->assumptionsSlitIds->contains(decisionLiteralId)){
        for(size_t i = 0; i < size; ++i){
            clingo_literal_t l = changes[i];
            const SolvingLiteral* slit = (SolvingLiteral*)prop->solver->initializer->mapSlitId2Slit->get(l);
            for(const Literal* plit: slit->programLiterals){
                if(prop->targetsDerivedFromAssumptions->contains(plit->id)) continue;
                #ifdef __debug__
                    LOG(LogLevel::DEBUG,"Derived ",prop->solver->program->mapLiteralId2Literal->get(plit->id)," from assumptions: ", prop->assumptions);
                #endif
                // prop->targetsDerivedFromAssumptions.emplace(plit->id);
                prop->targetsDerivedFromAssumptions->add(plit->id);
            }
        }  
    }

    #ifdef __debug__
        double elasped = elapsedTime(start);
        propagator->increaseStat("propagateTime", elasped);
    #endif
    return true;
}


void PropagatorGetDerivedFromAss::addAssumption(const clingo_literal_t& l){ this->assumptions.push_back(l); }
void PropagatorGetDerivedFromAss::clearAssumptions(){ 
    assumptions.clear(); 
    if(targetsDerivedFromAssumptions.get() != nullptr) targetsDerivedFromAssumptions->clear();
    if(assumptionsSlitIds.get() != nullptr) assumptionsSlitIds->clear();
}