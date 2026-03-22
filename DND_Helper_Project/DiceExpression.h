#pragma once
#include <vector>
#include <string>

class DiceExpression
{
private:
    int count;
    int sides;
    int modifier;

public:
    DiceExpression();
    DiceExpression(int count, int sides, int modifier);
    ~DiceExpression();

    int GetCount() const;
    int GetSides() const;
    int GetModifier() const;

    void SetCount(int count);
    void SetSides(int sides);
    void SetModifier(int modifier);

    int Roll(std::vector<int>& rolls) const;
    std::string ToString() const;
};