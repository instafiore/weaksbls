#include "utility.h"
#include "logger.h"
#include "./src/model/solver.h"



struct Statistics{

    
    void updateStats(const ClingoSolver* s) noexcept;

    void updateGenericStat(const std::string, const double) noexcept;
    void increaseGenericStat(const std::string, const double) noexcept;

    std::string toString() const noexcept;
    std::string toStringStatsSolver() const noexcept;
    std::string toStringGenericStats() const noexcept;

    static Statistics* getInstance() noexcept;        
    // std::unordered_map<std::string, double> statsClingo;
    std::unordered_map<std::string, double> statsSolver;
    std::unordered_map<std::string, double> statsLastSolve;
    std::unordered_map<std::string, double> genericStats;

    #ifdef __debug__
        std::unordered_map<std::string, std::unordered_map<std::string, double>> customStatsSolver;
    #endif  

private:
    static Statistics* instance;
    Statistics(){}
};

std::ostream& operator<<(std::ostream& out, const Statistics& stats);