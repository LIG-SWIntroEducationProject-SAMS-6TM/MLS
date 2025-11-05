// MLS.cpp
#include "MLS.h"
#include "FirePolicy.h"
#include <stdexcept>

void MLS::injectPolicy(std::unique_ptr<FirePolicy> p) {
    policy_ = std::move(p);
}

void MLS::UpdateMissileNum() {
    if (!policy_) {
        throw std::runtime_error("FirePolicy not injected");
    }
    MissileNum = policy_->consumeOnFire(MissileNum);
}
