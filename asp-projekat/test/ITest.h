#pragma once


class ITest {
protected:
    int count;
public:
    ITest(const int count) : count(count) {};
    virtual ~ITest() = default;
    virtual void run() const = 0;
    int get_count() const { return count; }
};
