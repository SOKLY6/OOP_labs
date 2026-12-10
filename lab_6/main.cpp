#include <iostream>
#include <memory>

#include "adapter/interface.h"
#include "models/quarterly_abonement.h"

int main() {
    MemoryRepository repository;
    CommandService commands(repository);
    QueryService queries(repository);
    AbonementFactories abonement_factories;
    abonement_factories.push_back(std::make_unique<MonthlyFactory>());
    abonement_factories.push_back(std::make_unique<AnnualFactory>());
    abonement_factories.push_back(std::make_unique<QuarterlyFactory>());
    CriterionFactories criterion_factories;
    criterion_factories.push_back(std::make_unique<VisitsFactory>());
    criterion_factories.push_back(std::make_unique<PriceFactory>());
    criterion_factories.push_back(std::make_unique<ActiveFactory>());
    ConsoleInterface interface(commands, queries, abonement_factories, criterion_factories,
                               std::cin, std::cout);
    interface.run();
}
