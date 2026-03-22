#pragma once
#include <string>

class Item
{
private:
    int id;
    std::string name;
    std::string type;
    int bonusValue;
    double weight;

public:
    Item();
    Item(int id, const std::string& name, const std::string& type, int bonusValue, double weight);
    ~Item();

    int GetId() const;
    std::string GetName() const;
    std::string GetType() const;
    int GetBonusValue() const;
    double GetWeight() const;

    void SetName(const std::string& name);
    void SetType(const std::string& type);
    void SetBonusValue(int bonusValue);
    void SetWeight(double weight);
};