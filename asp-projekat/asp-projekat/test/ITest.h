#pragma once

class ITest 
{
public:
	virtual ~ITest() = default;
	static void run() const = 0;
};