#include "CGeneticAlgorithm.h"
#include"GroupingEvaluator.h"



CGeneticAlgorithm::CGeneticAlgorithm( CGroupingEvaluator* evaluator, int iterations, double crossProb, double mutProb, int popSize)

   {
    this->evaluator = evaluator;

    this->iterations = iterations > 0 ? iterations : DEFAULT_ITERATIONS;
    this->crossProb = crossProb > 0 && crossProb < 1 ? crossProb : DEFAULT_CROSSPROB;
    this->mutProb = mutProb > 0 && mutProb < 1  ? mutProb : DEFAULT_MUTPROB;
    this->popSize = popSize > 0 ? popSize : DEFAULT_POPSIZE;

}




void CGeneticAlgorithm::runGeneticAlgorithm() {
    
    initializePopulation();

    bestIndividual.getSolution().clear();

    for (int generation = 0; generation < iterations; ++generation) {
        evaluateFitness();
        updateBestIndividual();

        vector<CIndividual> newPopulation;

        while (newPopulation.size() < popSize) {
            CIndividual& parent1 = selectParent();
            CIndividual& parent2 = selectParent();

           
            CIndividual child = parent1;
            if ((rand() / (double)RAND_MAX) < crossProb) {
                auto children = parent1.cross(parent2); // Вызов метода, возвращающего пару потомков

                children.first.mutation(mutProb);
                children.second.mutation(mutProb);

                newPopulation.push_back(children.first);
                if (newPopulation.size() < popSize) { // Проверяем, чтобы не выйти за пределы размера популяции
                    newPopulation.push_back(children.second);
                }
            }
            else {

                CIndividual child = parent1; // Если кроссовер не происходит, просто копируем родителя
                child.mutation(mutProb);
                newPopulation.push_back(child);
            }

            newPopulation.push_back(child);
        }

        population = newPopulation;
    }

    evaluateFitness();
    updateBestIndividual();


}

void CGeneticAlgorithm::initializePopulation() {

    if (!evaluator) {
        cerr << "Error: Evaluator is null. Cannot initialize population." << endl;
        return;
    }

    population.clear();
    for (int i = 0; i < popSize; ++i) {
        population.emplace_back(evaluator); // Создаем новую особь
    }
}


void CGeneticAlgorithm::initializePopulationModyfication(){
    
    population.clear();

    vector<CIndividual>genotypes;
    CIndividual bestGenotype;

    for (int i = 0; i < popSize; ++i) {
      
        genotypes.emplace_back(evaluator);
        genotypes.emplace_back(evaluator);
        genotypes.emplace_back(evaluator);

        bestGenotype = genotypes[0];

        for (CIndividual& individual : genotypes) {
            if (individual.fitness() < bestGenotype.fitness())
                bestGenotype = individual;
        }
        population.push_back(bestGenotype);
    }
}



void CGeneticAlgorithm::evaluateFitness() {
    for (CIndividual& individual : population) {
        individual.fitness(); // Вычисление фитнеса для каждой особи
    }
}

CIndividual& CGeneticAlgorithm::selectParent() {
    // Турнирный отбор
    int idx1 = rand() % population.size();
    int idx2;
    do {
        idx2 = rand() % population.size();
    } while (idx1 == idx2);

    return (population[idx1].fitness() < population[idx2].fitness()) ? population[idx1] : population[idx2];
}

void CGeneticAlgorithm::updateBestIndividual() {
    if (population.empty()) return;

    if (bestIndividual.getSolution().empty()) {
        bestIndividual = population[0];
    }

    for (const CIndividual& individual : population) {
        if (bestIndividual.fitness() > individual.fitness()) {
            bestIndividual = individual;
        }
    }
}

