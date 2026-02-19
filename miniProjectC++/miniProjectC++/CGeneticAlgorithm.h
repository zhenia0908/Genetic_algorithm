#ifndef CGENETICALGORITHM_H
#define CGENETICALGORITHM_H

#include<iostream>
#include<vector>
#include"CIndividual.h"
#include"Point.h"
#include"GroupingEvaluator.h"

using namespace std;
using namespace NGroupingChallenge;

class CGeneticAlgorithm {
public:
    
    CGeneticAlgorithm( CGroupingEvaluator* evaluator, int iterations, double crossProb, double mutProb, int popSize);

    void runGeneticAlgorithm(); // Основной метод запуска ГА


    vector<int> getBestSolution() const { return bestIndividual.getSolution(); } // Получение лучшего решения

    double getBestFitness() const { return bestIndividual.fitness(); }

  

private:
   
   const int DEFAULT_POPSIZE = 100;
   const int DEFAULT_ITERATIONS = 100;
   const double DEFAULT_MUTPROB = 0.1;
   const double DEFAULT_CROSSPROB = 0.6;
    vector<CIndividual> population;   // Текущая популяция
    int iterations;                   // Количество итераций
    int popSize;                      // Размер популяции
    double crossProb;                 // Вероятность кроссовера
    double mutProb;                   // Вероятность мутации

    CIndividual bestIndividual;       // Лучшее найденное решение

    CGroupingEvaluator* evaluator;
    void initializePopulation(); // Инициализация популяции
    void evaluateFitness();                                      // Оценка фитнеса всей популяции
    CIndividual& selectParent();                                  // Турнирный отбор
    void updateBestIndividual();   // Обновление лучшей особи

    void initializePopulationModyfication();
};

#endif
