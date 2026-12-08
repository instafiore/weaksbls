#pragma once
#include "./src/utils/utility.h"
#include "./src/model/program.h"
#include "./src/model/assigment.h"
#include "./src/model/solver.h"

inline std::unordered_set<std::string> getAlgorithmNames() {
    return {
        CONSTANTS::LSU,
        CONSTANTS::OBV,
        CONSTANTS::polosat,
        CONSTANTS::MB,
        CONSTANTS::MB_INC,
        CONSTANTS::OMB_C,
        CONSTANTS::OMB_C_INC,
        CONSTANTS::WMB,
        CONSTANTS::WMB_INC,
    };
}


inline std::unordered_set<std::string> getMrsBeaverIncAlgs() {
    return {
        CONSTANTS::noshift,
        CONSTANTS::shift,
        CONSTANTS::mixed,
    };
}

inline std::unordered_set<std::string> getPolarityHeuristics() {
    return {
        CONSTANTS::polarityHeuristicPol0,
        CONSTANTS::polarityHeuristicTORC
    };
}

ClingoAssignment* LSU(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* &&softLiterals = nullptr, UMNWeightFunction* weightFunction = nullptr, ClingoAssignment* upperBound = nullptr) noexcept;
ClingoAssignment* MB(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr) noexcept;
ClingoAssignment* OMB_C(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr) noexcept;
ClingoAssignment* OBV(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr, bool toUseUms = false) noexcept;
ClingoAssignment* MBInc(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr, double timeLimit = -1, size_t k = CONSTANTS::INFPlus64) noexcept;
ClingoAssignment* OMB_C_Inc(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr, double timeLimit = -1) noexcept;
ClingoAssignment* WMBInc(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr, double timeLimit = -1) noexcept;
ClingoAssignment* WMB(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}, Vector<const Literal*>* targetLiterals = nullptr) noexcept;

std::pair<ClingoAssignment*, const ClingoResult> polosat(ClingoSolver* solver, const std::vector<int32_t>& assumptions = {}) noexcept;