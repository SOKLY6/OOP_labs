#pragma once

#include <istream>
#include <ostream>
#include <string>
#include <string_view>

#include "service/service.h"

class ConsoleInterface final {
    private:
        CommandService& commands_;
        const QueryService& queries_;
        const AbonementFactories& abonement_factories_;
        const CriterionFactories& criterion_factories_;
        std::istream& input_;
        std::ostream& output_;

        std::string input_line(std::string_view prompt);
        int input_id(std::string_view prompt);
        std::size_t input_index(std::size_t size);
        std::unique_ptr<AbonementCriterion> input_criterion();
        int choose_session();
        int choose_abonement();
        int choose_visit();
        void print_session(const Session& session);
        void print_abonement(const Abonement& abonement, std::size_t visits);
        void print_visit(const Visit& visit);
        void print_abonements(const std::vector<AbonementResult>& rows);
        void menu();
        void execute(int action);

    public:
        ConsoleInterface(CommandService& commands, const QueryService& queries,
                         const AbonementFactories& abonement_factories,
                         const CriterionFactories& criterion_factories,
                         std::istream& input, std::ostream& output);
        void run();
};
