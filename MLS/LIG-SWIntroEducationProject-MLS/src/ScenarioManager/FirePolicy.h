#pragma once

class FirePolicy {
public:
    virtual ~FirePolicy() = default;
    // 현재 미사일 개수를 받아 정책에 따라 발사 후 남는 개수 반환
    virtual int consumeOnFire(int current) = 0;
};
