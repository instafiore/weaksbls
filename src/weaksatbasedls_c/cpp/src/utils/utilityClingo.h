#pragma once
#include <clingo.h>
#include "utilityCommon.h"



std::string from_symbol_to_string(clingo_symbol_t symbol) noexcept;

void handle_error(bool success,size_t line);

inline bool isTrue(const clingo_assignment_t *assignment, clingo_literal_t slit)noexcept{
    bool res ;
    clingo_assignment_is_true(assignment, slit, &res);
    return res ;
}

inline bool isFalse(const clingo_assignment_t *assignment, clingo_literal_t slit)noexcept{
    bool res ;
    clingo_assignment_is_false(assignment, slit, &res);
    return res ;
}

inline bool isUndef(const clingo_assignment_t *assignment, clingo_literal_t slit) noexcept{ return !isFalse(assignment, slit) && !isTrue(assignment, slit) ; }


void setVSIDSHeuristic(clingo_control_t* control);

inline std::vector<const SolvingLiteral*> undefinedLitearls(const clingo_assignment_t *assignment, const std::vector<const SolvingLiteral*>& literals) noexcept{
    std::vector<const SolvingLiteral*> undefinedLits;
    for(const SolvingLiteral* l: literals) if(isUndef(assignment, l->id)) undefinedLits.push_back(l);
    return undefinedLits;
}

inline std::vector<const SolvingLiteral*> trueLitearls(const clingo_assignment_t *assignment, const std::vector<const SolvingLiteral*>& literals) noexcept{
    std::vector<const SolvingLiteral*> trueLits;
    for(const SolvingLiteral* l: literals) if(isTrue(assignment, l->id)) trueLits.push_back(l);
    return trueLits;
}

inline std::vector<const SolvingLiteral*> falseLitearls(const clingo_assignment_t *assignment, const std::vector<const SolvingLiteral*>& literals) noexcept{
    std::vector<const SolvingLiteral*> falseLits;
    for(const SolvingLiteral* l: literals) if(isFalse(assignment, l->id)) falseLits.push_back(l);
    return falseLits;
}

inline std::unordered_map<const SolvingLiteral, TruthValue, Hasher>truthValuesOfLits(const clingo_assignment_t *assignment, const std::vector<const SolvingLiteral*>& literals) noexcept{
    std::unordered_map<const SolvingLiteral, TruthValue, Hasher> truthValues;
    for(const SolvingLiteral* l: literals) {
        if(isFalse(assignment, l->id)) truthValues[*l] = TruthValue(TruthValue::F);
        else if(isTrue(assignment, l->id)) truthValues[*l] = TruthValue(TruthValue::T);
        else truthValues[*l] = TruthValue(TruthValue::U);
    }
    return truthValues;
}

bool getMapKeyStatisticClingo(const clingo_statistics_t *stats, uint64_t parent_key, std::string name, uint64_t *out_key);
double getValueStatisticClingo(const clingo_statistics_t *stats, std::string path);
void setValueConfigurationClingo(clingo_configuration_t *conf, std::string path, std::string value);
bool printClingoStatisticClingo(const clingo_statistics_t *stats, uint64_t key, int depth=0);
bool printConfigurationClingo(const clingo_configuration_t *conf, clingo_id_t key, int depth=0);