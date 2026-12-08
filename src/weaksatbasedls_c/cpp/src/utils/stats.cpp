#include "stats.h"
#include "logger.h"

Statistics* Statistics::getInstance() noexcept{ if(instance == nullptr) instance = new Statistics(); return instance; }


void Statistics::updateStats(const ClingoSolver* s) noexcept{
    
    const clingo_statistics_t *stats;
    handleError(clingo_control_statistics(s->program->ctl, &stats));
    std::ostringstream oss;

    this->statsLastSolve["conflicts"] = getValueStatisticClingo(stats, "solving/solvers/conflicts");
    this->statsLastSolve["choices"] = getValueStatisticClingo(stats, "solving/solvers/choices");
    this->statsLastSolve["conflicts_analyzed"] = getValueStatisticClingo(stats, "solving/solvers/conflicts_analyzed");
    this->statsLastSolve["restarts"] = getValueStatisticClingo(stats, "solving/solvers/restarts");
    this->statsLastSolve["restarts_last"] = getValueStatisticClingo(stats, "solving/solvers/restarts_last");
    this->statsLastSolve["restarts_blocked"] = getValueStatisticClingo(stats, "solving/solvers/restarts_blocked");
    this->statsLastSolve["lits_conflict"] = getValueStatisticClingo(stats, "solving/solvers/extra/lits_conflict");
    #ifdef __debug__
        for(size_t i = 0; i < s->propagators.size(); ++i) customStatsSolver[" P("+ std::to_string(i)+ ")"] = s->propagators[i]->getStatistics();
    #endif
    this->statsLastSolve["time"] = getValueStatisticClingo(stats, "summary/times/solve");
    this->statsSolver["total_time"] = getValueStatisticClingo(stats, "accu/times/total");
}


void Statistics::updateGenericStat(const std::string key, const double value) noexcept{
    this->genericStats[key] = value;
}

void Statistics::increaseGenericStat(const std::string key, const double value) noexcept{
    auto it = this->genericStats.find(key);
    it == this->genericStats.end() ? this->genericStats[key] = value : it->second += value;
}

std::string Statistics::toString() const noexcept{ 
    std::ostringstream oss;
    oss<<"Statistics("<<this->toStringStatsSolver()<<","<<this->toStringGenericStats()<<")";
    return oss.str();
 }

std::string Statistics::toStringStatsSolver() const noexcept{
    std::ostringstream oss;
    if(this->statsLastSolve.size() > 0) oss<<"Last Call: "<<this->statsLastSolve;
    if(this->statsSolver.size() > 0) oss<<" Acc: "<<this->statsSolver;
    #ifdef __debug__
        if(this->customStatsSolver.size() > 0) oss<<" customStatsSolver: "<<customStatsSolver;
    #endif
    return oss.str();
}

std::string Statistics::toStringGenericStats() const noexcept{
    std::ostringstream oss;
    if(genericStats.size() > 0) oss<<" Generic: "<<this->genericStats;
    return oss.str();
}

inline Statistics* Statistics::instance = nullptr;

std::ostream& operator<<(std::ostream& out, const Statistics& stats){ return out<<stats.toString(); }