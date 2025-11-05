// MLS.h
#pragma once
#include <memory>

class FirePolicy;

class MLS {
public:
    // 상태 값
    int    MissileNum{ 0 };
    double Launch_x{ 0.0 };
    double Launch_y{ 0.0 };
    double Launch_z{ 0.0 };
    bool canFireMode = 0;
    // 정책 주입 (DI)
    virtual void injectPolicy(std::unique_ptr<FirePolicy> p);
    // 발사 신호가 들어왔을 때 정책에 맞춰 수량 갱신
    void UpdateMissileNum();

private:
    std::unique_ptr<FirePolicy> policy_;
};
