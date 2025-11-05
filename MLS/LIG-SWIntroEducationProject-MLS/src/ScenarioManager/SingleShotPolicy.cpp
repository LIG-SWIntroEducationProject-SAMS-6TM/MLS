// SingleShotPolicy.cpp
#include "SingleShotPolicy.h"
#include <algorithm>

int SingleShotPolicy::consumeOnFire(int current) {
    // 1¹ß ¹ß»ç
    return std::max(0, current - 1);
}
