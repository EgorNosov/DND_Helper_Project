#include "DiceExpression.h"
#include "GameException.h"
#include <cstdlib>

DiceExpression::DiceExpression() : count(1), sides(20), modifier(0)
{
}

DiceExpression::DiceExpression(int count, int sides, int modifier) : count(count), sides(sides), modifier(modifier)
{
    if (count <= 0)
        throw GameException("Dice count must be greater than 0.");

    if (sides <= 0)
        throw GameException("Dice sides must be greater than 0.");
}

DiceExpression::~DiceExpression()
{
}

int DiceExpression::GetCount() const
{
    return count;
}

int DiceExpression::GetSides() const
{
    return sides;
}

int DiceExpression::GetModifier() const
{
    return modifier;
}

void DiceExpression::SetCount(int count)
{
    if (count <= 0)
        throw GameException("Dice count must be greater than 0.");

    this->count = count;
}

void DiceExpression::SetSides(int sides)
{
    if (sides <= 0)
        throw GameException("Dice sides must be greater than 0.");

    this->sides = sides;
}

void DiceExpression::SetModifier(int modifier)
{
    this->modifier = modifier;
}

int DiceExpression::Roll(std::vector<int>& rolls) const
{
    rolls.clear();

    for (int i = 0; i < count; i++)
    {
        int value = (std::rand() % sides) + 1;
        rolls.push_back(value);
    }

    int total = 0;
    for (int value : rolls)
    {
        total += value;
    }

    return total + modifier;
}

std::string DiceExpression::ToString() const
{
    std::string result = std::to_string(count) + "d" + std::to_string(sides);

    if (modifier > 0)
    {
        result += "+" + std::to_string(modifier);
    }
    else if (modifier < 0)
    {
        result += std::to_string(modifier);
    }

    return result;
}