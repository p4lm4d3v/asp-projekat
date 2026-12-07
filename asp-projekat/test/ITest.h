#pragma once


class ITest {
public:
    virtual ~ITest() = default;
    virtual void run() const = 0;
};
