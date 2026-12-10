#pragma once

#include <cstddef>
#include <string>
#include <vector>

#include "repository/container.h"
#include "service/criterion.h"
#include "service/factory.h"

struct AbonementResult final {
    const Abonement* abonement;
    std::size_t visits;
};

class QueryService final {
    private:
        const CinemaReader& repository_;

    public:
        explicit QueryService(const CinemaReader& repository);
        const Session& find_session(int id) const;
        const Abonement& find_abonement(int id) const;
        const Visit& find_visit(int id) const;
        std::vector<const Session*> sessions() const;
        std::vector<const Visit*> visits() const;
        std::size_t visit_count(int abonement_id) const;
        std::vector<AbonementResult> abonements() const;
        std::vector<AbonementResult> select(const AbonementCriterion& criterion) const;
        std::size_t count(const AbonementCriterion& criterion) const;
        std::vector<AbonementResult> top(std::size_t n) const;
};

class CommandService final {
    private:
        CinemaRepository& repository_;
        void check_duplicate(int abonement_id, int session_id, int excluded_id = 0) const;
        void check_session_unused(int id) const;
        void check_abonement_unused(int id) const;

    public:
        explicit CommandService(CinemaRepository& repository);
        void add_session(std::string film, DateTime start, DateTime end);
        void add_abonement(const AbonementFactory& factory, std::string owner, double price,
                          DateTime registered);
        void register_visit(int abonement_id, int session_id);
        void edit_session(int id, std::string film, DateTime start, DateTime end);
        void edit_abonement(int id, std::string owner, double price);
        void edit_visit(int id, int session_id);
        void remove_session(int id);
        void remove_abonement(int id);
        void remove_visit(int id);
        void remove_abonements(const AbonementCriterion& criterion);
};
