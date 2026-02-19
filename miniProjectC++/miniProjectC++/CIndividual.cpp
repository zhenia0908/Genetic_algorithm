
#include <vector>
#include <memory> // Для std::unique_ptr
#include "Point.h"
#include "GroupingEvaluator.h"
#include"CIndividual.h"
#include "CGeneticAlgorithm.h"

using namespace std;
using namespace NGroupingChallenge;

CIndividual::CIndividual(){}

CIndividual::CIndividual(const CGroupingEvaluator* inputEvaluator)
    : evaluator(new CGroupingEvaluator(*inputEvaluator)), 
    solution(inputEvaluator->vGetPoints().size()) {     
    inicialize();
}

void CIndividual::inicialize() {
    for (size_t i = 0; i < solution.size(); ++i) {
        solution[i] = rand() % evaluator->iGetUpperBound() + evaluator->iGetLowerBound();
    }
}

CIndividual& CIndividual::operator=(const CIndividual& other) {
    if (this != &other) {
        solution = other.solution;
        evaluator = other.evaluator;
    }
    return *this;
}


void CIndividual::mutation( double MutProb) {
    if (MutProb < 0) { cerr << "Error" << endl; }
    for (size_t i = 0; i < solution.size(); ++i) {
        if ((rand() / (double)RAND_MAX) < MutProb) {
            solution[i] = rand() % evaluator->iGetUpperBound() + 1;
        }
    }
}


pair<CIndividual, CIndividual>  CIndividual::cross(const CIndividual& parent1) const {
  
    size_t size = parent1.solution.size(); // Размер генотипа
    CIndividual child1(evaluator); 
    CIndividual child2(evaluator);

    size_t crossoverPoint = rand() % size;

    for (size_t i = 0; i < crossoverPoint; ++i) {
        child1.getSolution()[i] = parent1.solution[i];
        child2.getSolution()[i] = solution[i];
    }
    for (size_t i = crossoverPoint; i < size; ++i) {
        child1.getSolution()[i] = solution[i];
        child2.getSolution()[i] = parent1.solution[i];
    }

    return make_pair(child1, child2);
}

    
double CIndividual::fitness() const {
    return evaluator->dEvaluate(solution);
}

vector<int> CIndividual::getSolution() const { return solution; }
void CIndividual::setSolution(const vector<int>& newSolution) { solution = newSolution; }