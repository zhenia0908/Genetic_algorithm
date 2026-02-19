#include<iostream>
#include"Point.h"
#include"CIndividual.h"
#include"CGeneticAlgorithm.h"
#include"GaussianGroupingEvaluatorFactory.h"
#include"GroupingEvaluator.h"

using namespace std;
using namespace NGroupingChallenge;

int main() {
	

    srand(time(nullptr)); 

    int numberOfGroups = 2;  
    int numberOfPoints = 5;  
    int numberOfDistributions = 1; 

    CGaussianGroupingEvaluatorFactory evaluatorFactory(numberOfGroups, numberOfPoints, numberOfDistributions);
    evaluatorFactory
        .cAddDimension(-10, 10, 1.0, 1.0)  // Диапазон оси X
        .cAddDimension(-10, 10, 1.0, 1.0); // Диапазон оси Y

    CGroupingEvaluator* pc_evaluator = evaluatorFactory.pcCreateEvaluator(42);
    vector<CPoint> points = pc_evaluator->vGetPoints();

 
    int iterations = 100;        
    double crossProb = 0.8;    
    double mutProb = 0.1;       
    int populationSize = 10;   

    CGeneticAlgorithm geneticAlgorithm(pc_evaluator, iterations, crossProb, mutProb, populationSize);
    geneticAlgorithm.runGeneticAlgorithm();

    
     double bestFitness = geneticAlgorithm.getBestFitness();
     vector<int> bestSolution = geneticAlgorithm.getBestSolution();

    
    cout << "\nBest solution found:\n";
    cout << "Fitness: " << bestFitness << endl;
    cout << "Genotype: ";
    for (int gene : bestSolution) {
        cout << gene << " ";
    }
    cout << endl;

   
    delete pc_evaluator; // Освобождаем память

	return 0;

}