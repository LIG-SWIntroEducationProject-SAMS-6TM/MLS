// SingleShotPolicy.h
#pragma once
#include "FirePolicy.h"

class SingleShotPolicy : public FirePolicy {
public:
    int consumeOnFire(int current) override;
};
