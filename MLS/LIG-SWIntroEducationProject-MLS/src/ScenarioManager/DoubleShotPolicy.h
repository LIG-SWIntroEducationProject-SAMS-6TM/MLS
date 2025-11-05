// DoubleShotPolicy.h
#pragma once
#include "FirePolicy.h"

class DoubleShotPolicy : public FirePolicy {
public:
    int consumeOnFire(int current) override;
};
