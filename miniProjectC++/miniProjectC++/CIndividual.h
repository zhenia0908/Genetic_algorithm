#ifndef CINDIVIDUAL_H
#define CINDIVIDUAL_H

#include <vector>
#include <memory> // Для std::unique_ptr
#include "Point.h"
#include "GroupingEvaluator.h"

using namespace std;
using namespace NGroupingChallenge;

class CIndividual {
public:
    
    CIndividual(const CGroupingEvaluator* inputEvaluator);
    void inicialize();
    CIndividual();

    
    CIndividual& operator=(const CIndividual& other);

    
    CIndividual(const CIndividual& other)
      : evaluator(other.evaluator), solution(other.solution){}

    
    void mutation(double mutProb);
    pair<CIndividual, CIndividual>  cross(const CIndividual& parent1) const;
    double fitness() const;

    vector<int> getSolution() const;
    void setSolution(const vector<int>& newSolution);
   

private:
    vector<int> solution;           // Решение (распределение точек по группам)генотип
    CGroupingEvaluator* evaluator; // Умный указатель на объект
};

#endif
