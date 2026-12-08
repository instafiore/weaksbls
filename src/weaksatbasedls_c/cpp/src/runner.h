#pragma once
#include "utils/logger.h"
#include "utils/constants.h"
#include "utils/utility.h"
#include "utils/args-parser/args-parser/all.hpp"
#include <iostream>
#include "runner.h"
#include "algorithms/algorithms.h"
#include "model/solver.h"


struct Runner{

    ClingoResult run();

};