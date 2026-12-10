#include "service/service.h"

#include <algorithm>
#include <iterator>
#include <map>
#include <stdexcept>
#include <utility>

QueryService::QueryService(const CinemaReader& repository) : repository_(repository) {}
const Session& QueryService::find_session(int id) const { return this->repository_.session(id); }
const Abonement& QueryService::find_abonement(int id) const { return this->repository_.abonement(id); }
const Visit& QueryService::find_visit(int id) const { return this->repository_.visit(id); }
std::vector<const Session*> QueryService::sessions() const { return this->repository_.sessions(); }
std::vector<const Visit*> QueryService::visits() const { return this->repository_.visits(); }

std::size_t QueryService::visit_count(int abonement_id) const {
    this->repository_.abonement(abonement_id);
    auto visits = this->repository_.visits();
    return static_cast<std::size_t>(std::count_if(visits.begin(), visits.end(),
        [abonement_id](const Visit* visit) { return visit->GetAbonementId() == abonement_id; }));
}

std::vector<AbonementResult> QueryService::abonements() const {
    auto abonements = this->repository_.abonements();
    auto visits = this->repository_.visits();
    std::map<int, std::size_t> counts;
    std::for_each(visits.begin(), visits.end(),
        [&counts](const Visit* visit) { ++counts[visit->GetAbonementId()]; });
    std::vector<AbonementResult> result;
    result.reserve(abonements.size());
    std::transform(abonements.begin(), abonements.end(), std::back_inserter(result),
        [&counts](const Abonement* abonement) {
            auto found = counts.find(abonement->GetId());
            return AbonementResult{abonement, found == counts.end() ? 0 : found->second};
        });
    return result;
}

std::vector<AbonementResult> QueryService::select(const AbonementCriterion& criterion) const {
    auto all = this->abonements();
    std::vector<AbonementResult> result;
    std::copy_if(all.begin(), all.end(), std::back_inserter(result),
        [&criterion](const AbonementResult& row) {
            return criterion.matches(*row.abonement, row.visits);
        });
    return result;
}

std::size_t QueryService::count(const AbonementCriterion& criterion) const {
    auto all = this->abonements();
    return static_cast<std::size_t>(std::count_if(all.begin(), all.end(),
        [&criterion](const AbonementResult& row) {
            return criterion.matches(*row.abonement, row.visits);
        }));
}

std::vector<AbonementResult> QueryService::top(std::size_t n) const {
    if (n == 0) { throw std::invalid_argument("N должно быть положительным"); }
    auto result = this->abonements();
    std::sort(result.begin(), result.end(), [](const AbonementResult& left, const AbonementResult& right) {
        if (left.visits != right.visits) { return left.visits > right.visits; }
        return left.abonement->GetId() < right.abonement->GetId();
    });
    if (n < result.size()) { result.resize(n); }
    return result;
}

CommandService::CommandService(CinemaRepository& repository) : repository_(repository) {}

void CommandService::check_duplicate(int abonement_id, int session_id, int excluded_id) const {
    auto visits = this->repository_.visits();
    auto found = std::find_if(visits.begin(), visits.end(), [=](const Visit* visit) {
        return visit->GetId() != excluded_id and visit->GetAbonementId() == abonement_id and
               visit->GetSessionId() == session_id;
    });
    if (found != visits.end()) { throw std::invalid_argument("Это посещение уже зарегистрировано"); }
}

void CommandService::check_session_unused(int id) const {
    auto visits = this->repository_.visits();
    if (std::any_of(visits.begin(), visits.end(), [id](const Visit* visit) {
        return visit->GetSessionId() == id;
    })) { throw std::invalid_argument("У сеанса есть посещения: сначала удалите их"); }
}

void CommandService::check_abonement_unused(int id) const {
    auto visits = this->repository_.visits();
    if (std::any_of(visits.begin(), visits.end(), [id](const Visit* visit) {
        return visit->GetAbonementId() == id;
    })) { throw std::invalid_argument("У абонемента есть посещения: сначала удалите их"); }
}

void CommandService::add_session(std::string film, DateTime start, DateTime end) {
    this->repository_.add_session(Session(this->repository_.next_session_id(), std::move(film), start, end));
}

void CommandService::add_abonement(const AbonementFactory& factory, std::string owner, double price,
                                  DateTime registered) {
    auto abonement = factory.create(this->repository_.next_abonement_id(), std::move(owner), price, registered);
    this->repository_.add_abonement(std::move(abonement));
}

void CommandService::register_visit(int abonement_id, int session_id) {
    auto& abonement = this->repository_.mutable_abonement(abonement_id);
    const auto& session = this->repository_.session(session_id);
    this->check_duplicate(abonement_id, session_id);
    if (not abonement.is_valid(session.GetStart())) {
        throw std::invalid_argument("Абонемент не допускает посещение этого сеанса");
    }
    this->repository_.add_visit(Visit(this->repository_.next_visit_id(), abonement_id, session_id));
    abonement.register_visit();
}

void CommandService::edit_session(int id, std::string film, DateTime start, DateTime end) {
    this->repository_.session(id);
    this->check_session_unused(id);
    this->repository_.update_session(Session(id, std::move(film), start, end));
}

void CommandService::edit_abonement(int id, std::string owner, double price) {
    this->repository_.mutable_abonement(id).edit(std::move(owner), price);
}

void CommandService::edit_visit(int id, int session_id) {
    const auto& visit = this->repository_.visit(id);
    const auto& session = this->repository_.session(session_id);
    this->check_duplicate(visit.GetAbonementId(), session_id, id);
    auto preview = this->repository_.abonement(visit.GetAbonementId()).clone();
    preview->cancel_visit();
    if (not preview->is_valid(session.GetStart())) {
        throw std::invalid_argument("Абонемент не допускает посещение нового сеанса");
    }
    this->repository_.update_visit(Visit(id, visit.GetAbonementId(), session_id));
}

void CommandService::remove_session(int id) {
    this->repository_.session(id);
    this->check_session_unused(id);
    this->repository_.erase_session(id);
}
void CommandService::remove_abonement(int id) {
    this->repository_.abonement(id);
    this->check_abonement_unused(id);
    this->repository_.erase_abonement(id);
}
void CommandService::remove_visit(int id) {
    const auto& visit = this->repository_.visit(id);
    auto& abonement = this->repository_.mutable_abonement(visit.GetAbonementId());
    this->repository_.erase_visit(id);
    abonement.cancel_visit();
}

void CommandService::remove_abonements(const AbonementCriterion& criterion) {
    auto selected = QueryService(this->repository_).select(criterion);
    std::vector<int> ids;
    ids.reserve(selected.size());
    for (const auto& row : selected) {
        this->check_abonement_unused(row.abonement->GetId());
        ids.push_back(row.abonement->GetId());
    }
    for (int id : ids) { this->repository_.erase_abonement(id); }
}
