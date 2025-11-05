// DoubleShotPolicy.cpp
#include "DoubleShotPolicy.h"
#include <algorithm>

int DoubleShotPolicy::consumeOnFire(int current) {
    // 2발 동시발사
    return std::max(0, current - 2);
}
